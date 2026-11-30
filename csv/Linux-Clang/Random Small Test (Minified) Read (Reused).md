
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1518.61 | 0.0557801 | 1068.89ms | 4926 | 2560 | 7622.48 | 3093.49 | 0.0559077 | 3.40421 | 14.4829 | 2.64698 | 0.00416048 | 3.03714e-05 | 3.80633e-06 | 1(Win) | true |
| simdjson (ondemand) | 1223.64 | 0.0956921 | 1143.37ms | 4926 | 640 | 8638.07 | 3839.21 | 0.0782019 | 4.1783 | 16.944 | 2.82988 | 0.0047963 | 3.07679e-05 | 6.0267e-06 | 2(Loss) | true |
