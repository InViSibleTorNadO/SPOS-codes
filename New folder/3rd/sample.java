public class sample {
    public native int addNumbers(int a, int b);

    static {
        System.loadLibrary("new");
    }

    public static void main(String[] args) {
        sample s = new sample();
        int a = 10;
        int b = 20;
        int result = s.addNumbers(a, b);
        System.out.println("Result: " + result);
    }
}
