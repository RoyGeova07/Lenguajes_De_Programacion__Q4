-- Escribe una función para eliminar el último elemento de la lista que se envía por parámetro, por ejemplo:
-- eliminarUlt [3,7,2]  // [3,7]
-- eliminarUlt "colas"  // "cola"

eliminar_ultimo_elemento::[a]->[a]
eliminar_ultimo_elemento[]=[]
eliminar_ultimo_elemento[_]=[]
eliminar_ultimo_elemento(x:xs)=x:eliminar_ultimo_elemento xs


main::IO()
main=do
    putStrLn"Escribe un texto: "
    entrada<-getLine
    putStrLn("Texto despues de eliminar: "++show(eliminar_ultimo_elemento(entrada)))
