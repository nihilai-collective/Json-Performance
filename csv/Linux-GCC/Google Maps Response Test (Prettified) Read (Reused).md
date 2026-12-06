
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2987.78 | 0.0908495 | 1592.19ms | 25388 | 160 | 8672.14 | 8103.65 | 0.0989315 | 1.73239 | 8.6494 | 1.44824 | 0.00193472 | 9.60099e-06 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2461.69 | 0.0719989 | 1763.29ms | 25388 | 320 | 16047 | 9835.48 | 0.0104839 | 2.1001 | 9.13156 | 1.59642 | 0.00227765 | 6.64684e-06 | 4.92359e-07 | 2(Loss) | true |
