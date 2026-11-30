#include "Application.h"
#include "Camera.h"
#include "Interacao.h"
#include "Peca.h"
#include "Tabuleiro.h"
#include "Texture.h"
#include <iostream>

// Os ponteiros permitem ao callback acessar os objetos criados no main.
struct MouseState {
    Camera* camera;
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

void mouse_button_callback(GLFWwindow* window, int button, int action, int) {
    if (action != GLFW_PRESS) {
        return;
    }

    MouseState* input = (MouseState*)glfwGetWindowUserPointer(window);
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        input->selecionada = -1;
        glfwSetWindowTitle(window, "Xadrez 3D | Clique para selecionar uma peca");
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
        glfwSetWindowTitle(window, "Xadrez 3D | Clique para selecionar uma peca");
    }
}

int main() {
    Application app(1100, 800, "Xadrez 3D | Clique para selecionar uma peca");
    if (!app.init()) {
        return 1;
    }

    Shader shader("shaders/cena.vert", "shaders/cor.frag");
    Shader textureShader("shaders/cena.vert", "shaders/textura.frag");
    if (!shader.isValid() || !textureShader.isValid()) {
        return 1;
    }
    Texture texture("res/images/madeira.jpg");
    if (!texture.isValid()) {
        return 1;
    }

    Tabuleiro tabuleiro;
    std::vector<Peca*> pecas = criarPecas();
    Camera camera;
    GLFWwindow* window = app.getWindow();
    MouseState input;
    input.camera = &camera;
    input.pecas = &pecas;
    input.selecionada = -1;
    glfwSetWindowUserPointer(window, &input);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    std::cout << "W/A/S/D: caminhar | Setas: olhar | Q/Z: altura | Esc: sair\n"
                 "Clique esquerdo: selecionar, depois mover | Direito: cancelar\n"
                 "Movimentos livres para casas vazias; sem turnos ou captura.\n"
              << std::flush;

    double lastTime = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        double now = glfwGetTime();
        camera.processInput(window, (float)(now - lastTime));
        lastTime = now;

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        if (width == 0 || height == 0) {
            glfwWaitEvents();
            continue;
        }

        glClearColor(0.11f, 0.14f, 0.18f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glm::mat4 view = camera.view();
        glm::mat4 projection = perspective(width, height);

        textureShader.use();
        textureShader.setBool("selected", false);
        textureShader.setMat4("view", view);
        textureShader.setMat4("projection", projection);
        textureShader.setInt("texture1", 0);
        texture.bind();
        tabuleiro.drawBase(textureShader);

        shader.use();
        shader.setBool("selected", false);
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        tabuleiro.drawCasas(shader);

        for (std::size_t i = 0; i < pecas.size(); i++) {
            bool selecionada = input.selecionada == (int)i;
            pecas[i]->desenhar(shader, textureShader, selecionada);
        }
        glfwSwapBuffers(window);
    }

    // Cada new precisa do delete correspondente antes de fechar o OpenGL.
    for (std::size_t i = 0; i < pecas.size(); i++) {
        delete pecas[i];
    }
    pecas.clear();
    return 0;
}
