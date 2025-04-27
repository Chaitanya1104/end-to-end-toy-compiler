mkdir -p output
# mkdir -p output/astdotfile
# mkdir -p output/astdotpng
cd src 
make
echo "Generate 3AC code on Testcases"
for file in ../testcase/*.cpp
do  
    filename=$(basename -- "$file")
    filename="${filename%.*}"
    echo "Running parser on $filename"
    ./parser < "$file" > "../output/$filename.txt"
    # mv "./output/x86.asm" "../output/$filename.asm"
    #mv "../ast.dot" "../output/astdotfile/$filename.dot"
    #dot -Tpng "../output/astdotfile/$filename.dot" -o "../output/astdotpng/$filename.png"
done
make clean
