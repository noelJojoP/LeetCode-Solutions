class Solution {
    public char shift(int c,int n)
    {
        return (char)(c+(n-'0'));

    }
    public String replaceDigits(String s) {
        char word[] = s.toCharArray();
        int size = word.length;
        for(int i = 1;i<size;i = i+2)
        {
            word[i] = shift(word[i-1],word[i]);
        }
        return new String(word);
    }
}