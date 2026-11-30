
----
### Apache Builds Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1490.61 | 0.0162937 | 8032.6ms | 94653 | 4890 | 476091 | 60557.9 | 0.0460537 | 3.39266 | 16.7131 | 3.34734 | 0.00752151 | 1.32807e-05 | 6.88987e-06 | 1(Win) | true |
| simdjson (ondemand) | 821.786 | 0.122397 | 6617.79ms | 94653 | 160 | 2.8921e+06 | 109844 | 0.0983326 | 6.15194 | 31.3112 | 6.18791 | 0.00983342 | 3.77695e-05 | 2.84592e-05 | 2(Loss) | true |
