
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 949.188 | 0.126311 | 1275.64ms | 4630 | 320 | 11048.1 | 4651.88 | 0.0214249 | 5.46901 | 23.7359 | 4.57689 | 0.00239741 | 6.277e-05 | 2.02484e-06 | 1(Win) | true |
| simdjson (ondemand) | 927.361 | 0.0616018 | 1298.47ms | 4630 | 1280 | 11011.9 | 4761.37 | 0.0239993 | 5.59079 | 26.9333 | 4.68186 | 0.00143308 | 9.83734e-05 | 4.3534e-05 | 2(Loss) | true |
