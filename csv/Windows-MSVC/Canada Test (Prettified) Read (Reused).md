
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1476.71 | 0.788722 | 6516.62ms | 5373214 | 40 | 2.99631e+10 | 3.47008e+06 | 0.415906 | 1.67655 | 1(Win) | true |
| Jsonifier (two-stage) | 1365.22 | 1.63031 | 6613.25ms | 5373214 | 80 | 2.99565e+11 | 3.75345e+06 | 1.37904 | 1.81346 | 2(Loss) | true |
| simdjson (ondemand) | 453.985 | 0.253354 | 8466.65ms | 5373214 | 30 | 2.45337e+10 | 1.12874e+07 | 1.83348 | 5.45349 | 3(Loss) | true |
| Glaze | 395.277 | 0.913059 | 9514.23ms | 5373214 | 40 | 5.60431e+11 | 1.29638e+07 | 1.82382 | 6.26349 | 4(Loss) | true |
