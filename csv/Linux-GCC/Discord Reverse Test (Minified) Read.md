
----
### Discord Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 696.702 | 0.01949 | 8478.92ms | 56369 | 4890 | 1.10591e+06 | 77160.2 | 0.0142354 | 7.31631 | 34.2949 | 7.09402 | 0.0100557 | 3.95582e-05 | 2.36682e-05 | 1(Win) | true |
| simdjson (ondemand) | 197.836 | 0.110248 | 7069.01ms | 56369 | 160 | 1.43592e+07 | 271728 | 0.31644 | 25.5972 | 132.849 | 28.2524 | 0.0343887 | 8.18269e-05 | 5.10032e-05 | 2(Loss) | true |
