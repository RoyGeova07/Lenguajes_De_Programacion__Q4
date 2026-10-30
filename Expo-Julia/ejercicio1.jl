function calcular(a::Int,b::Int)

    return a+b

end

function calcular(a::String,b::String)

    return a*b
    
end

function calcular(a::Float64,b::Float64)
    
    return a*b

end


println(calcular("Hola"," Roy"))
println(calcular(15,14))
println(calcular(15.421,144.32))

println("==============================")

function factorial_propio(n::Int)

    n<0&&throw(ArgumentError("No se permiten numeros negativos"))

    resultado=big(1)#permite calcular factoriales grandes utilizando enteros de precisión arbitraria.
    for i in 1:n

        resultado=resultado*i

    end

    return resultado
    
end
n=4

@show n #esta macro muestra la expresion y su valor 
resultado=factorial_propio(n)
println("El factorial de ",n, " es: ",resultado)