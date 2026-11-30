
----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7180.5 | 0.0310848 | 3182.59ms | 183677 | 1280 | 73604.7 | 24394.9 | 0.0314707 | 0.704568 | 3.69028 | 0.5053 | 0.000420937 | 6.28226e-06 | 4.53411e-06 | 1(Win) | true |
| simdjson (ondemand) | 6337.6 | 0.0725947 | 3513.77ms | 183677 | 640 | 257662 | 27639.5 | 0.033936 | 0.799367 | 3.9869 | 0.444215 | 0.000948472 | 2.18624e-06 | 1.16543e-06 | 2(Loss) | true |
