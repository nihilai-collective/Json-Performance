
----
### Apache Builds Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1309.91 | 0.063221 | 925.062ms | 2632 | 640 | 939.276 | 1916.22 | 0.0401342 | 3.94843 | 15.9787 | 3.12956 | 0.00213478 | 0.00011042 | 5.22416e-05 | 1(Win) | true |
| simdjson (ondemand) | 678.449 | 0.0398636 | 1100.58ms | 2632 | 2560 | 5568.4 | 3699.72 | 0.175844 | 7.54314 | 29.4445 | 5.96201 | 0.0124541 | 6.20369e-05 | 1.26152e-05 | 2(Loss) | true |
