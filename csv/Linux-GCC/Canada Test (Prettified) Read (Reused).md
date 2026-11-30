
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2241.37 | 0.0980698 | 8287.94ms | 5373214 | 80 | 4.02162e+08 | 2.28623e+06 | 0.121145 | 2.23262 | 12.0134 | 2.48098 | 0.00560297 | 0.028088 | 0.000220797 | 1(Win) | true |
| simdjson (reflection) | 2204.1 | 0.104166 | 8381.68ms | 5373214 | 160 | 9.38379e+08 | 2.32489e+06 | 0.138024 | 2.26798 | 10.897 | 1.78176 | 0.00402635 | 0.0499923 | 0.00018815 | 2(Loss) | true |
| Jsonifier (two-stage) | 2136.35 | 0.074691 | 8625.67ms | 5373214 | 160 | 5.13549e+08 | 2.39863e+06 | 0.161044 | 2.32938 | 12.0798 | 2.31418 | 0.00700303 | 0.0523829 | 0.0002273 | 3(Loss) | true |
| simdjson (ondemand) | 1987.13 | 0.120333 | 9213.59ms | 5373214 | 80 | 7.7032e+08 | 2.57874e+06 | 0.281235 | 2.49824 | 11.5825 | 2.00526 | 0.00491981 | 0.0507686 | 0.000396804 | 4(Loss) | true |
| Glaze | 1756.57 | 0.174417 | 10090.7ms | 5373214 | 40 | 1.03556e+09 | 2.91722e+06 | 0.582581 | 2.83375 | 13.8606 | 2.43509 | 0.00436139 | 0.0304449 | 0.000152688 | 5(Loss) | true |
