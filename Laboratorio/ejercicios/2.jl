#ARCHIVO CON UN ERROR: ")" 
#ejercicio n(n+1)/2
function calcular_suma(n))

    total=0
    for i in 1:n

        total=total+i

    end
    return total
    
end

#medir tiempo y mostrar la informacion en memoria
@time resultado=calcular_suma(4)    
println("Resultado: ",resultado))

))

