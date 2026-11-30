
----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16589.1 | 0.595365 | 761.606ms | 7376 | 2560 | 16315.6 | 424.032 | 0.495541 | 0.342495 | 1.0583 | 0.160249 | 0.000135999 | 2.62147e-05 | 7.83792e-06 | 1(Win) | true |
| Glaze | 3960.23 | 0.207903 | 903.128ms | 7376 | 4890 | 66685.7 | 1776.24 | 0.322166 | 1.32812 | 3.79799 | 0.61307 | 0.000148827 | 3.01924e-05 | 1.24208e-05 | 2(Loss) | true |
| simdjson (reflection) | 487.668 | 0.0827992 | 2185.41ms | 7376 | 4890 | 697515 | 14424.4 | 0.536913 | 10.4928 | 39.3884 | 8.02386 | 0.014738 | 0.000215423 | 0.00013807 | 3(Loss) | true |
