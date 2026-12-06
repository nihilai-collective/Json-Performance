
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 2999.02 | 0.0991903 | 5331.06ms | 631514 | 320 | 1.26969e+07 | 200819 | 0.0682986 | 1.67967 | 5.91547 | 0.898966 | 0.00775548 | 0.00466392 | 3.15215e-06 | 1(Win) | true |
| Jsonifier (generic) | 2869.05 | 0.156246 | 5536.36ms | 631514 | 320 | 3.44237e+07 | 209916 | 0.414269 | 1.76235 | 5.88752 | 0.959924 | 0.0109285 | 0.00204948 | 3.71132e-06 | 2(Loss) | true |
