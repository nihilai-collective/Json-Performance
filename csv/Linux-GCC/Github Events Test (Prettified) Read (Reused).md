
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2602.76 | 0.206136 | 2956.02ms | 65103 | 1280 | 3.09493e+06 | 23854.3 | 0.0247536 | 0.950085 | 1(Win) | true |
| simdjson (reflection) | 2291.48 | 0.107911 | 3259.82ms | 65103 | 2560 | 2.18846e+06 | 27094.7 | 0.209069 | 1.07925 | 2(Loss) | true |
| Jsonifier (two-stage) | 2148.77 | 0.442344 | 3434.35ms | 65103 | 80 | 1.30687e+06 | 28894.2 | 0.00519107 | 1.15101 | 3(Loss) | true |
| Glaze | 2125.2 | 0.223359 | 3342.97ms | 65103 | 320 | 1.36257e+06 | 29214.7 | 0.0603355 | 1.16336 | 4(Loss) | true |
| simdjson (ondemand) | 1636.48 | 0.472569 | 4262.54ms | 65103 | 80 | 2.57158e+06 | 37939.3 | 0.306855 | 1.51179 | 5(Loss) | true |
