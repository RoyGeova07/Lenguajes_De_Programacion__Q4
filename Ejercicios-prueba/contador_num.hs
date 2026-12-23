
-- contadorNum es el conteo de numeros del parametro
-- contadorNum "1234abd" //4
-- contadorNum "abc2" //1
-- contadorNum "abc" //0

contadorNum :: String -> Int
contadorNum []=0
contadorNum (x:xs)
    |esNumero x=1+contadorNum xs
    |otherwise=contadorNum xs

esNumero :: Char -> Bool
esNumero caracter=caracter>='0'&&caracter<='9'

main :: IO()
main=do 
    putStrLn"Esribe un texto:"
    entrada<-getLine
    putStrLn("Cantidad de numeros: "++show(contadorNum entrada))

