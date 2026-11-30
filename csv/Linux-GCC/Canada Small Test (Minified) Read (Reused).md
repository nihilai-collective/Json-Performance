
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 955.129 | 0.0695498 | 1273.82ms | 4630 | 640 | 6616.22 | 4622.95 | 0.262904 | 5.40909 | 23.7171 | 4.60324 | 0.00335009 | 3.61096e-05 | 1.01242e-05 | 1(Win) | true |
| simdjson (ondemand) | 906.413 | 0.12994 | 1317.62ms | 4630 | 80 | 3205.41 | 4871.41 | 0.0986931 | 5.73445 | 27.1834 | 4.72851 | 0.00269438 | 0.000172786 | 5.93952e-05 | 2(Loss) | true |
