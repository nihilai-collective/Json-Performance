
----
### Apache Builds Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1145.13 | 0.0194077 | 8651.33ms | 94653 | 2560 | 599163 | 78827.6 | 0.0515706 | 4.40902 | 20.575 | 4.20449 | 0.010949 | 1.77457e-05 | 1.23106e-05 | 1(Win) | true |
| simdjson (ondemand) | 703.82 | 0.0276959 | 6925.68ms | 94653 | 2560 | 3.23011e+06 | 128255 | 0.129852 | 7.18578 | 35.1357 | 7.03586 | 0.0129618 | 2.99367e-05 | 2.25742e-05 | 2(Loss) | true |
