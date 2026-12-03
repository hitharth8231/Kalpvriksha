int sherlockAndAnagrams(char* s) {

    int n = strlen(s);
    int answer = 0;

    for(int i = 0; i < n; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            int freq1[26] = {0};
            int freq2[26] = {0};

            for(int k = 0; i+k < n && j+k < n; k++)
            {
                freq1[s[i+k] - 'a']++;
                freq2[s[j+k] - 'a']++;

                int flag = 1;

                for(int p = 0; p < 26; p++)
                {
                    if(freq1[p] != freq2[p])
                    {
                        flag = 0;
                        break;
                    }
                }

                if(flag)
                    answer++;
            }
        }
    }

    return answer;
}

