#include "Figuras.hpp"

namespace IVJ
{
    Figuras::Figuras(int l, const sf::Color& relleno, const sf::Color& contorno)
        :CE::Objeto{},f_lados{l},f_crelleno{relleno},f_ccontorno{contorno}
    {
    }

    //RECTANGULO
    Rectangulo::Rectangulo(float ancho, float largo, const sf::Color& relleno, const sf::Color& contorno)
    :Figuras{4,relleno,contorno}, rect_img{sf::RectangleShape({ancho,largo})},w{ancho},h{largo}
    {
        rect_img.setFillColor(f_crelleno);
        rect_img.setOutlineColor(f_ccontorno);
        rect_img.setOutlineThickness(3);
        rect_img.setOrigin({ancho/2.f,largo/2.f});
    }


    void Rectangulo::draw(sf::RenderTarget& target, sf::RenderStates state) const 
    {
        state.transform *= getTransform();
        target.draw(rect_img);
        sf::CircleShape pivote{10.f};
        pivote.setFillColor(f_ccontorno);
        pivote.setOrigin({10.f,10.f});
        pivote.setPosition(rect_img.getPosition());

        target.draw(pivote);

    }
    void Rectangulo::onUpdate(float dt)
    {
        rect_img.setPosition({transform->posicion.x,transform->posicion.y});
        (void)dt;
    }


    // TRIANGULO
    Triangulo::Triangulo(float tam_lado, const sf::Color& relleno, const sf::Color& contorno)
        // Llama al constructor de Figuras con 3 lados
        : Figuras{3, relleno, contorno}, tri_img{tam_lado, 3}, lado{tam_lado} 
    {
        tri_img.setFillColor(relleno);
        tri_img.setOutlineColor(contorno);
        tri_img.setOutlineThickness(3);
        // Colocamos el origen en el centro para que rote/escale correctamente
        tri_img.setOrigin({tam_lado, tam_lado}); 
    }

    void Triangulo::draw(sf::RenderTarget& target, sf::RenderStates state) const 
    {
        state.transform *= getTransform();
        target.draw(tri_img);
        
        // Dibujar el mismo pivote que pusiste en Rectángulo
        sf::CircleShape pivote{10.f};
        pivote.setFillColor(f_ccontorno);
        pivote.setOrigin({10.f, 10.f});
        pivote.setPosition(tri_img.getPosition());
        target.draw(pivote);
    }

void Triangulo::onUpdate(float dt)
    {
        tiempo_local += dt;
        
        // Movimiento de onda: Avanza constante en X, y oscila en Y usando Seno
        transform->velocidad.x = 80.f; // Velocidad de avance
        transform->velocidad.y = std::sin(tiempo_local * 5.f) * 200.f; // 5 es la velocidad de oscilación, 200 la amplitud de la onda

        tri_img.setPosition({transform->posicion.x, transform->posicion.y});
    }
    
    










  //CIRCULLO
    Circulo::Circulo(float radio,const sf::Color &relleno, const sf::Color& contorno):
     Figuras{32,relleno,contorno}, circ_img{radio,32},radio{radio}
     {
        circ_img.setFillColor(relleno);
        circ_img.setOutlineColor(contorno);
        circ_img.setOutlineThickness(3);
        circ_img.setOrigin({radio,radio});
     }

     void Circulo::onUpdate(float dt){
        tiempo_local += dt;
        
        // Movimiento circular: Coseno para X, Seno para Y
        transform->velocidad.x = std::cos(tiempo_local * 3.f) * 150.f;
        transform->velocidad.y = std::sin(tiempo_local * 3.f) * 150.f;

        circ_img.setPosition({transform->posicion.x,transform->posicion.y});
     }



    void Circulo::draw(sf::RenderTarget& target, sf::RenderStates state) const 
    {
        state.transform *= getTransform();
        target.draw(circ_img);
        sf::CircleShape pivote{10.f};
        pivote.setFillColor(f_ccontorno);
        pivote.setOrigin({10.f,10.f});
        pivote.setPosition(circ_img.getPosition());

        target.draw(pivote);

    }






    
    

}
