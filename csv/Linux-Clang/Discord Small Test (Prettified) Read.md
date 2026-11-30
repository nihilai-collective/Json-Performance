
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1931.23 | 0.0381625 | 1055.29ms | 6701 | 2560 | 4082.49 | 3309.07 | 0.0350476 | 2.69682 | 11.0075 | 1.98955 | 0.000909729 | 4.00477e-05 | 1.11341e-05 | 1(Win) | true |
| simdjson (ondemand) | 1792.71 | 0.03552 | 1077.38ms | 6701 | 640 | 1026.09 | 3564.76 | 0.0918243 | 2.90659 | 11.5902 | 1.90195 | 0.00113369 | 1.53895e-05 | 2.33174e-07 | 2(Loss) | true |
