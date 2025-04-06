mkdir -p output
mkdir -p output/astdotfile
mkdir -p output/astdotpng
cd src 
make
echo "Performing Syntax analysis on Testcases"
for file in ../testcase/*.cpp
do  
    filename=$(basename -- "$file")
    filename="${filename%.*}"
    echo "Running parser on $filename"
    ./parser < "$file" > "../output/$filename.txt"
    #mv "../ast.dot" "../output/astdotfile/$filename.dot"
    #dot -Tpng "../output/astdotfile/$filename.dot" -o "../output/astdotpng/$filename.png"
done
make clean
