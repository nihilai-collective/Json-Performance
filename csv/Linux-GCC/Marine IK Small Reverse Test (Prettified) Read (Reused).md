
----
### Marine IK Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1519.02 | 0.0403525 | 1956.77ms | 18245 | 1280 | 27347 | 11454.6 | 0.0102091 | 3.39462 | 15.1844 | 3.14388 | 0.00383354 | 1.20324e-05 | 2.61202e-06 | 1(Win) | true |
| simdjson (ondemand) | 956.311 | 0.100376 | 2687.85ms | 18245 | 160 | 53366.2 | 18194.7 | 0.0142232 | 5.37442 | 26.6074 | 5.37709 | 0.00544636 | 2.46643e-05 | 8.56399e-06 | 2(Loss) | true |
