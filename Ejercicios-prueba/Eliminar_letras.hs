-- Escribe una función para devolver los digitos que se envían por parámetro, por ejemplo:
-- eliminarLetras "abc123"  // "123"
-- eliminarLetras "abc"     // ""
-- eliminarLetras "123"     // "123"

eliminar_letras::String->String
eliminar_letras[]=[]
eliminar_letras(x:xs)
    |es_digito x=x:eliminar_letras xs
    |otherwise=eliminar_letras xs

es_digito::Char->Bool
es_digito c=c>='0'&&c<='9'

main::IO()
main=do
    putStrLn"Escribe un texto: "
    entrada<-getLine
    putStrLn("Texto despues de eliminar: "++show(eliminar_letras(entrada)))
