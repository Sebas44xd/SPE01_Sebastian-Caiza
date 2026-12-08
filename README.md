# SPE01_Sebastian-Caiza
#ejerciciotaller1_2dobimestre
Preguntas de Reflexión:
1. ¿En qué momento exacto del reto su proceso pasó del estado Running a Asleep?
En el código solicitado por el reto, cuando ya tengo mi código hecho y ejecuto el ./temporizador 2, mi proceso nace y entra al main() ahi entra en el estado "Running" pero ahora exactamente donde sucede el cambio al estado "Asleep" donde el sistema operativo pausa temporalmente un proceso y lo saca del procesador CPU, esto lo hace porque no puede o no necesita seguir ejecutando dichas instrucciones. En mi código para que suceda dicho cambio sucede dentro del while(1) y el pasuse() sirve como una syscall que practicamente le dice al Kernel del Linux "No tengo nada más que hacer y hasta que me llegue una señal no voy a estorbar". Y justo en ese momento el planificador lo coloca en espera interrumpible (Asleep).

2. ¿Qué ocurre si elimina la línea alarm(1) de dentro de la función manejadora? ¿Por qué sucede esto?
Viendolo desde la lógica que armamos el código lo primero que pasaria es que si ejecuto mi  ./temporizador 3 sin esa linea mi manejador, pasaria 1 segundo, imprime "Faltan 3 segundos" y luego el cursor se quedaria colgado y nunca llegaria al BOOM. Ademas el proceso se quedará dormido hasta que lo mate con Ctrl + C.

3. ¿Por qué cree que es necesario declarar la variable global como volatile?
Es para evitar el problema del compilador gcc, es decir al optimizar directamente el procesador asume un valor de la variable que es constante que no se modifica en el tiempo. Además al entrar nuevas señales, el kernel manda una interrupción asincronica el (SIGALRM) detiene el flujo y salta a ejecutar mi_manejador(), donde ejecuta tiempo-- directo sobre la memoria. Es decir sino tuviera el volatile el programa seguirira leyendo una copia vieja guardada sin saber que el manejador ya cambio o se modifico.

4. ¿Qué diferencia fundamental existe entre usar sleep() y usar alarm() + pause()?
El enfoque principal de sleep(n) es el bloqueo lineal simple, ejemplo si yo colocase sleep(3) mi hilo simplemente se cogela durante 3 segundos seguidos. En ese tiempo el programa se queda inactivo, no se permite ejecutar más codigo salvo que se aborte la señal sleep.

Y el alarm() + pause (), el pause () supende el proceso en estado Asleep sin gastar CPU y alarm() le pide al kernel que envie notificación asincronica cuando pase el tiempo.

Conclusión Personal:
La verdad me parecio curioso como en esta práctica usamos el GITHUB para la realización de este, ya que era mi primera vez usandolo si tuve varios problemas al momento de vincularlo con mi powershell, ya que por alguna razon mi git se bloqueo y no permitia la modificación a menos de que este fijo se hable con el soporte tecnico. Pero ya al momento de crear con otra cuenta si me funciono pero me serivio como experiencia de que sino funciona al primer intento no es por poner mal los comandos en el powershell sino el Git directamente. Además en la práctica pude evidenciar como los estados de un proceso no se desperdician en los recursos de la CPU, al probar con los pasos guiados se evidencio como un proceso no necesita varias ciclos para que pase el tiempo directo puedo hacer syscall como pause() que permiten pasar de estado Asleep hasta que el kernel lo despierte mediante SIGALRM. Y por ultimo se me quedo claro que debo tener en cuenta la variable global en este caso volatile sig_atomic_t con esta los cambios hechos de forma asincronica dentro de un programa se visualiza de mejor manera.



