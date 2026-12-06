
----
### Apache Builds Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1327.06 | 0.0714607 | 910.144ms | 2632 | 160 | 292.313 | 1891.46 | 0.0399984 | 3.96319 | 16.2272 | 3.13678 | 0.00415084 | 6.64894e-05 | 4.74924e-06 | 1(Win) | true |
| simdjson (ondemand) | 704.26 | 0.116154 | 1073.58ms | 2632 | 40 | 685.548 | 3564.12 | 0.0278313 | 7.40156 | 29.3727 | 5.96201 | 0.0113032 | 0.000104483 | 1.8997e-05 | 2(Loss) | true |
