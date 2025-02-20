mkdir output
cd src 
make
echo "Performing Lexical analysis on Testcases"
for file in ../testcase/*.cpp
do  
    filename=$(basename -- "$file")
    filename="${filename%.*}"
    echo "Running lexer on $filename"
    ./parser < "$file" > "../output/$filename.txt"
done
make clean
