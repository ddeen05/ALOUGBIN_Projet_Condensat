## 📄 **2. FICHIER `Makefile`** (à la racine)

```makefile
CC = gcc
CFLAGS = -Wall -Wextra
LIBS = -lcrypto
TARGET = projet
SRC = src/projet.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LIBS)
