
----
### Discord Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 934.076 | 0.0351347 | 9297.57ms | 83958 | 1280 | 1.16102e+06 | 85719.6 | 0.127821 | 5.45095 | 24.2777 | 5.0778 | 0.00790364 | 2.01366e-05 | 9.7519e-06 | 1(Win) | true |
| simdjson (ondemand) | 300.776 | 0.228901 | 7010.19ms | 83958 | 40 | 1.48523e+07 | 266207 | 0.00878626 | 17.0844 | 89.349 | 18.922 | 0.0222659 | 1.57817e-05 | 8.3375e-06 | 2(Loss) | true |
