#Una macro es na herramienta que permite modificar o preparar un codigo antes de que julia lo ejecute 



#ejercicio n(n+1)/2
function calcular_suma(n)

    total=0
    for i in 1:n

        total=total+i

    end
    return total
    
end

#medir tiempo y mostrar la informacion en memoria
@time resultado=calcular_suma(4)    
println("Resultado: ",resultado)











#tiempo total medido 
#numero de asignaciones de memoria 
#memoria asignada 
#proporcion del tiempo relacionada con la compilacion 


