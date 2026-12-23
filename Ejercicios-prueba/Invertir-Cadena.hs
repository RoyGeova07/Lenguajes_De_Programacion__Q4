-- Escribe una función para invertir el orden de los carácteres que se envían por parámetro, por ejemplo:
-- invertirCadena "abcd"  // "dcba"
-- invertirCadena "aeiou" // "uoiea"
invertir_cadena::String->String
invertir_cadena cadena=invertirAux cadena[]
    where 
        invertirAux::String->String->String 
        invertirAux[]acum=acum
        invertirAux(x:xs)acum=invertirAux xs(x:acum)

invertir_c::[a]->[a]
invertir_c[]=[]
invertir_c(x:xs)=invertir_c xs++[x]

main :: IO ()
main=do
    putStrLn"Ingrese un texto: "
    entrada<-getLine
    putStrLn("Cadena invertida a: "++show(invertir_c(entrada)))
