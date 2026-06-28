Unidad 4

Controles de la Simulacion

Inicia la aplicacion en el estado de espera. Los comandos disponibles son:

* [ESPACIO] o [ENTER]: Inicia la simulacion (Transicion de `WAITING` a `RUNNING`).
* [FLECHA IZQUIERDA] / [FLECHA DERECHA]: Aplica fuerzas horizontales continuas sobre la esfera roja para guiarla.
* [R]: En estado `RUNNING`: Teletransporta la pelota a su posicion inicial superior y limpia sus velocidades.
* En estado `FINISHED`: Reinicia por completo el entorno fisico y el temporizador, regresando al menu de inicio.
 
* El testeo de los Sensores: Lleva la pelota a los rectangulos. Vas a ver que la pelota los atraviesa (se uso `isSensor = true`). Cuando la pelota esta adentro del Azul (izquierda) o del Verde (derecha), el sensor brilla y te avisa en pantalla que el evento se activo. Al salir, se apaga.
* El testeo de las Paredes: al tocar los bordes de la pantalla, va a rebotar fisicamente y la pared va a parpadear en blanco. y mostrara que colisiono con una pared.
