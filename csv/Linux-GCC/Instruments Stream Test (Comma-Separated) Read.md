
----
### Instruments Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1676.98 | 0.0537021 | 7746.02ms | 4197495 | 80 | 1.31461e+08 | 2.38706e+06 | 0.0225902 | 3.01332 | 15.9893 | 3.22259 | 0.000598348 | 0.0841472 | 0.000884995 | 1(Win) | true |
| simdjson (ondemand) | 1055.41 | 0.114653 | 5860.42ms | 4197495 | 80 | 1.51288e+09 | 3.79289e+06 | 0.0713927 | 4.78619 | 22.1512 | 4.42603 | 0.00502276 | 0.101982 | 0.00102902 | 2(Loss) | true |
