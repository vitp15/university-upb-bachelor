# Homework 1

> Local 150 points

## Task 1 (servere)
> I solved this with a Greedy alghoritm, At each moment I find the optimal solution
> between current optimal and next element in vector by next formula:  
> Verify what power will be for second element if i will keep current of element with minimal power 
> If they wont be smaller than minimal save this minimal power and current as optimal else optimal power will be 
> average of minimal power and power of the second element if they will have current of minimal element 
> and optimal current will be geted from this formula | el2.current - optimal.current | = el2.power - optimal. 
> power.  
> 
> Time complexity: O(n)  
> Space complexity: O(1)

## Task 2 (colorare)
> I noticed this things:  
> If H rectangle is first, colors = 6 (3*2)  
> If V is first colors = 3  
> If H after H its * 3  
> If V after H its * 1 (2 ^ 0 or 3 ^ 0)  
> If V after V its * 2  
> If H after V its * 2  
> Knowing this I know that final result will be (2 ^ exponent2) * (3 ^ exponent3)  
> I will remember only this exponents and then I will calulate result using Divide et Impera alghoritm:  
> p = 1  
> while (exponent != 1)  
> &nbsp; if (exponent % 2 == 0)  
> &nbsp; &nbsp; base *= base; &nbsp;exponent /= 2;  
> &nbsp; else :  
> &nbsp; &nbsp; p *= base; &nbsp; exponent--;  
> result will be p * base  
> also (a * b) % mod = ((a % mod) * (b % mod)) % mod  
>
> Time complexity: O(log(n))  
> Space complexity: O(1)

## Task 3 (compresie)
> I solve this with a Greedy alghoritm at each step get maxim of first elements from vectors (in code i use queue for convenience), 
>  then from second vector try to use elements in order while their sum < another vector element. 
> If elements sum are equal with another element (or elements sum at that moment) count++, if at the final we have elements in a 
> vector that we dont use return -1 else return count
>
> Time complexity: O(n + m) n and m are size of two vectors  
> Space complexity: O(1)

## Task 4 (criptat)
> I solved this task with a dynamic programming alghoritm 
> First i save words in my struct vector where I has its total length and a vector with number of appereances of each characther 
> .Then I calculate maximum posible size for each characther and select maximum from them as final result  
> Maximum size for character I get in this way:  
> Sort vector descending by appereances / total_length if they are equal sort by total_length descending, 8 * log(n) (8 are 
> maximum distinct characthers).  
> Then at each step store in a vector maximum length and 
> appereances number in formated word with curent word and words 
> from 0 to current  
> When i try to append a new word search in all vector if i can to obtain a better maximum.
> In a local variable store maximum (to have it without iterating one more time in vector)
> Final result will be maximum length that i can obtain
>
> Time complexity: O(8(nlog(n) + n^2)) => O(n^2)  
> Space complexity: O(n)

## Task 5 (oferta)
> I solved this task with a dynamic programming alghoritm  
> I use a matrix where on lines i store sums that i can make with elemnts until current position 
> This matrix has 3 colons, on first are sums if current element aren used in a combination, 
> on second I store value that will be added to elements on line - 1 if current element are last 
> from a combination o 2 elements , on third column store value that will be added to elements 
> on line - 2 if current element are last from a combination of 3 elements
> I store maximum k sums on each position (select minimal that i can in next algorithm if they are more options than k)  
> For first column i calculate sums with this formula:  
> dp[i][0] = myMerge(dp[i - 1][0..2]) + v[i],
> myMerge is a function that merge 3 vectors and dont save dublicates (for column1 and column2 values will be dp[i - 2][0] 
> \+ dp[i - 1][1][0] and dp[i - 3][0] + dp[i - 1][2][0]) 
> , it work in O(n), because we start with vectors with one value 
> next mereges will have sorted vectors as arguments  
> Second column and third will have only one value as above 
> (if you want all sums they are on dp[i - 1 and i - 2][0] + curr_value)  
> For second column:  
> dp[i][1][1] = v[i] - discount(v[i], v[i - 1])  
> For third column:  
> dp[i][2][1] = v[i - 1] + v[i] - discount(v[i], v[i - 1], v[i - 2])  
> To get k min_sum i use myMerge one more time on dp[n + 1] and on column 0 now 
> I will have all current k sums at final, and i select and return dp[n + 1][0][k] or -1 if dp[n + 1][0][0] < k  
> (when I store sum in each position I use vector and at index 0 I always have number of sums that will be on that vector ex: dp[i][0][0] will be number of sums on colum0 that can 
> be formed with i elements)
>
> Time complexity: O(n * k)  
> Space complexity: O(n * (k + 2)) => O(n * k)
