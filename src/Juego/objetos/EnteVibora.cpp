#include "EnteVibora.hpp"
#include <Motor/Render/Render.hpp>

namespace IVJ
{
    EnteVibora::EnteVibora(float tamLado,
                           const sf::Color& relleno,
                           const sf::Color& contorno)
        : Triangulo{tamLado, relleno, contorno}
    {
       
    }

    void EnteVibora::onUpdate(float dt)
    {

        auto pos = getTransformada()->posicion;
        switch(direccion)
        {
            case Direccion::Arriba:    pos.y -= velocidad * dt; break;
            case Direccion::Abajo:     pos.y += velocidad * dt; break;
            case Direccion::Izquierda: pos.x -= velocidad * dt; break;
            case Direccion::Derecha:   pos.x += velocidad * dt; break;
        }
        setPosicion(pos.x, pos.y);


        Triangulo::onUpdate(dt);

        auto cuerpo = getComponente<ICPartesCuerpo>();
        if(!cuerpo) return;

        const CE::Vector2D posActualCabeza = getTransformada()->posicion;

        for(std::size_t i = 0; i < cuerpo->partes.size(); ++i)
        {
            ICParte& parte = *cuerpo->partes[i];

   
            if(!parte.hacerAccion)
            {
                parte.timer.curr_frame++;
                if(parte.timer.curr_frame >= parte.timer.max_frame)
                    parte.hacerAccion = true;
            }

  
            CE::Vector2D posRef = (i == 0)
                ? posActualCabeza
                : cuerpo->partes[i - 1]->pos->posicion;

            parte.historial.encolar(posRef);


            if(parte.hacerAccion && parte.historial.tamanio() > HISTORIAL_MAX)
            {
                CE::Vector2D destino = parte.historial.alFrente();
                parte.historial.desencolar();

                parte.pos->posicion = destino;
                parte.parte->setPosicion(destino.x, destino.y);
            }

            parte.parte->onUpdate(dt);
        }
    }

 
    void EnteVibora::draw(sf::RenderTarget& target, sf::RenderStates state) const
    {
    
        auto cuerpo = getComponente<ICPartesCuerpo>();
        if(cuerpo)
        {
            
            for(int i = static_cast<int>(cuerpo->partes.size()) - 1; i >= 0; --i)
            {
                const ICParte& parte = *cuerpo->partes[i];
                if(parte.hacerAccion)
                    target.draw(*parte.parte, state);
            }
        }

       
        Triangulo::draw(target, state);
    }
}