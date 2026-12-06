
----
### Apache Builds Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1279.41 | 0.0597266 | 912.75ms | 2632 | 2560 | 3515.02 | 1961.9 | 0.11346 | 4.10809 | 16.2747 | 3.21315 | 0.00688031 | 6.76767e-05 | 8.01434e-06 | 1(Win) | true |
| simdjson (ondemand) | 743.473 | 0.0324749 | 1053.75ms | 2632 | 4890 | 5878.21 | 3376.14 | 0.146376 | 6.98833 | 30.9046 | 5.90692 | 0.00953205 | 7.00052e-05 | 1.282e-05 | 2(Loss) | true |
