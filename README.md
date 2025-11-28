#Порядок сборки (перед каждой сборкой рекомендуется удалять папку \build\ "rmdir /S /Q build")

cmake -S . -B build
cmake --build build --config Release


#Запуск тестов

cd build\tests\Release
unit_tests.exe


#Данные для тестов можно заменить перед сборкой в \tests\data


#Готовый .exe с .dll лежат в дирректории:

 \build\app\Release\


#Пример запуска

scanner.exe --base base.cvs --log report.log --path c:\folder

или

scanner.exe --base base.cvs --log report.log --path c:\folder --treads [число потоков]


#Пути к базе хэшей и логам - относительные
#Путь к сканируемой папке  - абсолютный
