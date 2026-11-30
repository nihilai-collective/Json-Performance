
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2369.08 | 0.0557285 | 832.403ms | 2821 | 2560 | 1025.28 | 1135.6 | 0.158633 | 2.25967 | 8.18681 | 1.46296 | 0.000672412 | 5.31726e-05 | 8.58516e-06 | 1(Win) | true |
| simdjson (ondemand) | 2066.65 | 0.0542164 | 848.971ms | 2821 | 2560 | 1275.19 | 1301.78 | 0.239064 | 2.55659 | 9.48033 | 1.55902 | 0.000687644 | 0.000110638 | 5.76037e-05 | 2(Loss) | true |
