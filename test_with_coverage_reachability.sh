./build/src/reachability/VDSProject_reachability

lcov --capture --directory ./ --no-external --exclude ./gtest --output-file lcov.info

lcov --remove lcov.info '*test/*' --output-file lcov.info
echo "Generated *.info file with coverage data."

echo "==================================================================="
genhtml lcov.info --output-directory coverage

echo "Generated summary into htmls to be read with VSCode lcov extension."
lcov --list lcov.info 
