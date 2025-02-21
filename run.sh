mkdir output
cd src 
make
echo "Performing Syntax analysis on Testcases"
for file in ../testcase/*.cpp
do  
    filename=$(basename -- "$file")
    filename="${filename%.*}"
    echo "Running parser on $filename"
    ./parser < "$file" > "../output/$filename.txt"
done
make clean
