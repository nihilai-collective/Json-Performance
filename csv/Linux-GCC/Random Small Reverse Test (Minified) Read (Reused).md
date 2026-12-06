
----
### Random Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 978.418 | 0.0702378 | 1283.82ms | 5094 | 160 | 1945.94 | 4965.18 | 0.0450436 | 5.31069 | 23.6928 | 4.44955 | 0.00685979 | 0.000181586 | 5.5212e-05 | 1(Win) | true |
| simdjson (ondemand) | 548.844 | 0.12096 | 1692.16ms | 5094 | 160 | 18341.1 | 8851.36 | 0.0436889 | 9.41949 | 39.0287 | 7.59541 | 0.0229596 | 3.19003e-05 | 4.90773e-06 | 2(Loss) | true |
