
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2148.43 | 0.103285 | 1343.8ms | 11579 | 30 | 845.454 | 5139.83 | 0.142473 | 2.32958 | 10.9944 | 2.0405 | 0.00243256 | 8.34845e-05 | 4.31816e-05 | 1(Win) | true |
| Jsonifier | 2062.74 | 0.258624 | 1367.08ms | 11579 | 320 | 61339.4 | 5353.36 | 0.208598 | 2.42394 | 11.2817 | 2.34295 | 0.00329368 | 1.26846e-05 | 8.09655e-07 | 2(Loss) | true |
| simdjson (ondemand) | 2039.4 | 0.153481 | 1382.67ms | 11579 | 30 | 2071.9 | 5414.63 | 0.0110799 | 2.49885 | 11.8975 | 1.90707 | 0.00144227 | 3.16665e-05 | 2.01514e-05 | 3(Loss) | true |
| Glaze | 1743.6 | 0.0981154 | 1472.79ms | 11579 | 2560 | 98846.8 | 6333.21 | 0.428116 | 2.86944 | 13.1969 | 2.48683 | 0.00373501 | 2.45595e-05 | 5.80253e-06 | 4(Loss) | true |
