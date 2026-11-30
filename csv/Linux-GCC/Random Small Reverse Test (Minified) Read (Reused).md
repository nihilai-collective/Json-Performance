
----
### Random Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 977.993 | 0.0930078 | 1250.97ms | 4926 | 80 | 1596.78 | 4803.51 | 0.11124 | 5.32289 | 23.9896 | 4.70443 | 0.00995991 | 4.5676e-05 | 2.2838e-05 | 1(Win) | true |
| simdjson (ondemand) | 507.976 | 0.0618494 | 1687.37ms | 4926 | 640 | 20938.9 | 9248.07 | 0.0527028 | 10.0431 | 42.8281 | 8.49878 | 0.0231013 | 3.4257e-05 | 2.85475e-06 | 2(Loss) | true |
