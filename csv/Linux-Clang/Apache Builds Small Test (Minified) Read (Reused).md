
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2366.86 | 0.0621624 | 829.135ms | 2632 | 4890 | 2125.17 | 1060.51 | 0.173179 | 2.25524 | 9.3219 | 1.57905 | 0.00128161 | 0.000105901 | 3.21666e-05 | 1(Win) | true |
| simdjson (ondemand) | 1969.1 | 0.0452963 | 849.613ms | 2632 | 4890 | 1630.3 | 1274.73 | 0.0766101 | 2.7045 | 10.4385 | 1.72454 | 0.000763064 | 6.55764e-05 | 1.35193e-05 | 2(Loss) | true |
