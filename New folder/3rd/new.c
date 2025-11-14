#include <jni.h>
#include <stdio.h>

JNIEXPORT jint JNICALL Java_sample_addNumbers(JNIEnv *env, jobject obj, jint a, jint b) {
    int sum = a + b;
    printf("Adding %d + %d = %d\n", a, b, sum);
    return sum;
}

















/*
# 0) Install JDK and C toolchain
sudo apt update
sudo apt install -y openjdk-21-jdk build-essential

# 1) Set JAVA_HOME for this shell
export JAVA_HOME="$(dirname "$(dirname "$(readlink -f "$(which javac)")")")"

# 2) Go to your project folder (adjust path)
cd /path/to/your/project

# 3) Compile Java and generate JNI header
javac -h . sample.java

# 4) Build the shared library (.so) with gcc instead of g++
gcc -fPIC -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/linux" -shared -o libnew.so new.c

# 5) Run Java (enable native access to suppress warnings)
java --enable-native-access=ALL-UNNAMED -Djava.library.path=. sample

*/
