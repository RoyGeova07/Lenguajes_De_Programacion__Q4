module CadenaPalabras(cadena)where
import Data.Sequence(Seq,ViewL(..),(|>))
import qualified Data.Sequence as Seq

cadena::String->String->[String]->Maybe[String]
cadena start end dictionary|
    start==end=Just[start]|
    otherwise=bfs[[start]][start]
    where 
        palabras_validas=dictionary
        bfs[]_=Nothing
        bfs(path:queue)visitado
            |last path==end=Just path   
            |otherwise= 
                let actual=last path
                    vecinos=
                        [palabra
                        |palabra<-palabras_validas
                        ,palabra`notElem`visitado
                        ,con_una_letra_de_diferencia actual palabra
                        ]

                    nuevo_camino=map(\palabra->path++[palabra])vecinos
                    nuevo_visitado=visitado++vecinos
                in bfs(queue++nuevo_camino)nuevo_visitado


con_una_letra_de_diferencia palabra1 palabra2=length palabra1==length palabra2&&length(filter id(zipWith(/=)palabra1 palabra2))==1