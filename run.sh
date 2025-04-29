mkdir -p output
# mkdir -p output/astdotfile
# mkdir -p output/astdotpng
cd src 
make
echo "Generate Assembly code on Testcases"
for file in ../testcase/*.cpp
do  
    filename=$(basename -- "$file")
    filename="${filename%.*}"
    echo "Compiling on $filename"
    ./compiler < "$file" > "../output/$filename.s"
    # mv "./output/x86.asm" "../output/$filename.asm"
    #mv "../ast.dot" "../output/astdotfile/$filename.dot"
    #dot -Tpng "../output/astdotfile/$filename.dot" -o "../output/astdotpng/$filename.png"
done
make clean
