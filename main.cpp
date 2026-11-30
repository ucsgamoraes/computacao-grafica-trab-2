#include "Application.h"
#include "Camera.h"
#include "Interacao.h"
#include "Luz.h"
#include "Peca.h"
#include "Sombra.h"
#include "Tabuleiro.h"
#include "Texture.h"
#include <iostream>

// Os ponteiros permitem aos callbacks acessar os objetos criados no main.
struct AppState {
    Camera* camera;
    Luz* luz;
    std::vector<Peca*>* pecas;
    int selecionada;
};

glm::mat4 perspective(int width, int height) {
    float proporcao = (float)width / height;
    return glm::perspective(glm::radians(45.0f), proporcao, 0.1f, 100.0f);
}

bool casaOcupada(const std::vector<Peca*>& pecas, int linha, int coluna) {
    for (std::size_t i = 0; i < pecas.size(); i++) {
        if (pecas[i]->linha == linha && pecas[i]->coluna == coluna) {
            return true;
        }
    }
    return false;
}

std::string tituloPadrao(const Luz& luz) {
    if (luz.ehManual()) {
        return "Xadrez 3D | Luz: Manual (T/G/F/H, R/V) | L alterna";
    }
    return "Xadrez 3D | Luz: Orbita | L alterna";
}

void key_callback(GLFWwindow* window, int key, int, int action, int) {
    if (action != GLFW_PRESS) {
        return;
    }
    if (key == GLFW_KEY_ESCAPE) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
        return;
    }
    if (key == GLFW_KEY_L) {
        AppState* state = (AppState*)glfwGetWindowUserPointer(window);
        if (state && state->luz) {
            state->luz->alternarModo();
            if (state->selecionada < 0) {
                glfwSetWindowTitle(window, tituloPadrao(*state->luz).c_str());
            }
        }
    }
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int) {
    if (action != GLFW_PRESS) {
        return;
    }

    AppState* input = (AppState*)glfwGetWindowUserPointer(window);
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        input->selecionada = -1;
        glfwSetWindowTitle(window, tituloPadrao(*input->luz).c_str());
        return;
    }
    if (button != GLFW_MOUSE_BUTTON_LEFT) {
        return;
    }

    double x, y;
    int windowWidth, windowHeight, width, height;
    glfwGetCursorPos(window, &x, &y);
    glfwGetWindowSize(window, &windowWidth, &windowHeight);
    glfwGetFramebufferSize(window, &width, &height);
    if (width <= 0 || height <= 0) {
        return;
    }

    Ray ray;
    if (!cursorRay(x, y, windowWidth, windowHeight, width, height,
                   input->camera->view(), perspective(width, height), ray)) {
        return;
    }

    std::vector<Peca*>& pecas = *input->pecas;
    if (input->selecionada < 0) {
        input->selecionada = selecionarPeca(ray, pecas);
        if (input->selecionada >= 0) {
            std::string description = pecas[input->selecionada]->descricao();
            std::cout << "Selecionada: " << description << std::endl;
            std::string title = "Xadrez 3D | " + description
                              + " | Clique no destino; direito cancela";
            glfwSetWindowTitle(window, title.c_str());
        }
    } else {
        int linha, coluna;
        if (!destinoNoTabuleiro(ray, linha, coluna)) {
            std::cout << "Destino fora do tabuleiro; selecao mantida." << std::endl;
            return;
        }
        Peca* peca = pecas[input->selecionada];
        if (casaOcupada(pecas, linha, coluna)) {
            std::string casa;
            casa += (char)('A' + coluna);
            casa += (char)('1' + linha);
            std::cout << "Casa " << casa << " ocupada; selecao mantida." << std::endl;
            std::string title = "Xadrez 3D | " + peca->descricao()
                              + " | Casa " + casa + " ocupada; escolha outra";
            glfwSetWindowTitle(window, title.c_str());
            return;
        }
        std::string before = peca->descricao();
        peca->mover(linha, coluna);
        std::cout << "Movimento: " << before << " para " << peca->descricao() << std::endl;
        input->selecionada = -1;
        glfwSetWindowTitle(window, tituloPadrao(*input->luz).c_str());
    }
}

void configurarIluminacao(Shader& s, const glm::mat4& view, const glm::mat4& projection,
                          const glm::mat4& lightSpaceMatrix, const Luz& luz,
                          const Camera& camera) {
    s.use();
    s.setBool("selected", false);
    s.setMat4("view", view);
    s.setMat4("projection", projection);
    s.setMat4("lightSpaceMatrix", lightSpaceMatrix);
    s.setVec3("lightPos", luz.getPosicao());
    s.setVec3("lightColor", luz.getCor());
    s.setVec3("viewPos", camera.position());
    s.setInt("shadowMap", 1);
}

int main() {
    Application app(1100, 800, "Xadrez 3D | Luz: Orbita | L alterna");
    if (!app.init()) {
        return 1;
    }

    Shader shader("shaders/cena.vert", "shaders/cor.frag");
    Shader textureShader("shaders/cena.vert", "shaders/textura.frag");
    Shader sombraShader("shaders/sombra.vert", "shaders/sombra.frag");
    Shader luzShader("shaders/cena.vert", "shaders/luz.frag");
    if (!shader.isValid() || !textureShader.isValid() ||
        !sombraShader.isValid() || !luzShader.isValid()) {
        return 1;
    }

    Texture texMadeira("res/images/madeira.jpg");
    Texture texDetalhe("res/images/detalhe.jpg");
    if (!texMadeira.isValid() || !texDetalhe.isValid()) {
        return 1;
    }

    Sombra sombra(2048, 2048);
    if (!sombra.isValid()) {
        return 1;
    }

    Tabuleiro tabuleiro;
    std::vector<Peca*> pecas = criarPecas();
    Camera camera;
    Luz luz;

    GLFWwindow* window = app.getWindow();
    AppState input;
    input.camera = &camera;
    input.luz = &luz;
    input.pecas = &pecas;
    input.selecionada = -1;
    glfwSetWindowUserPointer(window, &input);
    glfwSetKeyCallback(window, key_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    std::cout << "Camera: W/A/S/D caminhar | Setas: olhar | Q/Z: altura\n"
                 "Luz: L alterna (orbita / manual) | Manual: T/G/F/H mover, R/V altura\n"
                 "Pecas: clique esquerdo seleciona/move | Direito cancela | Esc: sair\n"
              << std::flush;

    double lastTime = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        double now = glfwGetTime();
        float deltaTime = (float)(now - lastTime);
        lastTime = now;

        camera.processInput(window, deltaTime);
        luz.atualizar(window, camera, deltaTime);

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        if (width == 0 || height == 0) {
            glfwWaitEvents();
            continue;
        }

        glm::mat4 lightSpaceMatrix = luz.matrizEspacoLuz();

        // 1o passo: renderiza a cena sob o ponto de vista da luz no mapa de profundidade.
        sombra.iniciarPasso();
        sombraShader.use();
        sombraShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
        tabuleiro.drawBase(sombraShader);
        tabuleiro.drawCasas(sombraShader);
        for (std::size_t i = 0; i < pecas.size(); i++) {
            pecas[i]->desenharSombra(sombraShader);
        }
        sombra.encerrarPasso(width, height);

        // 2o passo: renderiza a cena normalmente usando iluminação e o mapa de sombras.
        glClearColor(0.08f, 0.10f, 0.14f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glm::mat4 view = camera.view();
        glm::mat4 projection = perspective(width, height);

        sombra.bindMapa(1);

        configurarIluminacao(textureShader, view, projection, lightSpaceMatrix, luz, camera);
        textureShader.setInt("texture1", 0);
        texMadeira.bind(0);
        tabuleiro.drawBase(textureShader);

        configurarIluminacao(shader, view, projection, lightSpaceMatrix, luz, camera);
        tabuleiro.drawCasas(shader);

        for (std::size_t i = 0; i < pecas.size(); i++) {
            bool selecionada = input.selecionada == (int)i;
            pecas[i]->desenhar(shader, textureShader, texMadeira, texDetalhe, selecionada);
        }

        // Indicador visual da posição atual da fonte de luz.
        luzShader.use();
        luzShader.setMat4("view", view);
        luzShader.setMat4("projection", projection);
        luzShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
        luz.desenharIndicador(luzShader);

        glfwSwapBuffers(window);
    }

    // Cada new precisa do delete correspondente antes de fechar o OpenGL.
    for (std::size_t i = 0; i < pecas.size(); i++) {
        delete pecas[i];
    }
    pecas.clear();
    return 0;
}
