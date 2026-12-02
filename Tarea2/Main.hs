module Main where 

import CadenaPalabras(cadena)
import Data.List(intercalate)
import Data.Char (toLower,isSpace)

limpiar_palabra::String->String
limpiar_palabra=map toLower .dropWhile isSpace . reverse . dropWhile isSpace . reverse

main::IO()

main=do
    putStrLn"===================="
    putStrLn" JUEGO DE PALABRAS EN CADENAS"
    putStrLn"===================="
    contenido<-readFile"wordlist.txt"
    let diccionario=map(map toLower)(lines contenido)
    putStrLn"Cantidad de palabras:"
    print(length diccionario)

    putStrLn""

    putStrLn"Ingrese una palabra inicial: "
    inicio<-getLine

    putStrLn"Ingrese una palabra final: "
    final<-getLine

    let inicio_limpio=limpiar_palabra inicio 
        final_limpio=limpiar_palabra final

    putStrLn""
    putStrLn"Buscando cadena........"
    putStrLn""

    let result=cadena inicio_limpio final_limpio diccionario

    case result of 
        Just camino->do
            putStrLn"Cadena encontrada: "
            putStrLn(intercalate" -> "camino)

            putStrLn""
            putStrLn"Numero de pasos"
            print(length camino-1)

        Nothing ->do
            putStrLn"No se encontra una cadena entre esas palabras "