
----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10914.2 | 0.242654 | 775.835ms | 4390 | 4890 | 4236.71 | 383.594 | 0.367777 | 0.504786 | 2.21298 | 0.301822 | 0.000232216 | 1.93785e-05 | 2.46889e-06 | 1(Win) | true |
| Glaze | 3615.1 | 0.373875 | 858.599ms | 4390 | 320 | 5999.2 | 1158.1 | 0.317132 | 1.43354 | 5.77836 | 0.859453 | 0.00057873 | 3.06093e-05 | 6.40661e-06 | 2(Loss) | true |
