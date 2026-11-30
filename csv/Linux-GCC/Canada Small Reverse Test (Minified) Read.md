
----
### Canada Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 737.726 | 0.11602 | 1321.83ms | 4630 | 160 | 7715.43 | 5985.3 | 0.0135731 | 7.02374 | 31.1803 | 6.27689 | 0.00601512 | 0.000102592 | 7.15443e-05 | 1(Win) | true |
| simdjson (ondemand) | 690.721 | 0.0374551 | 1373.12ms | 4630 | 2560 | 14676.3 | 6392.61 | 0.101636 | 7.40446 | 35.422 | 6.58834 | 0.00381319 | 7.3991e-05 | 3.25661e-05 | 2(Loss) | true |
