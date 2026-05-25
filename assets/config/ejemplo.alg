inicio-programa
    variables: numeroDeElementos, promedio, i, elemento

    leer numeroDeElementos

    promedio = 0

    repite (i, 1, numeroDeElementos)
        leer elemento
        promedio = promedio + elemento
    fin-repite

    promedio = promedio / numeroDeElementos

    si (promedio >= 6) entonces
        escribir "Aprobado con promedio: ", promedio
    fin-si

    si (promedio < 6) entonces
        escribir "No aprobado. Promedio: ", promedio
    fin-si

fin-programa
