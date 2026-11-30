
----
### Google Maps Response Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 742.731 | 0.0729116 | 8492.72ms | 4203058 | 30 | 4.64497e+08 | 5.39677e+06 | 0.0987094 | 6.80257 | 29.7974 | 6.07437 | 0.0273058 | 0.0884162 | 0.00623049 | 1(Win) | true |
| simdjson (ondemand) | 636.951 | 0.0459903 | 9849.7ms | 4203058 | 80 | 6.70103e+08 | 6.29303e+06 | 0.337239 | 7.92612 | 32.7025 | 5.95173 | 0.0322478 | 0.101263 | 0.0111428 | 2(Loss) | true |
