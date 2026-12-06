
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16822.3 | 0.0564885 | 1251.1ms | 94653 | 2560 | 23521.2 | 5365.99 | 0.0271311 | 0.308099 | 1.73926 | 0.117757 | 2.19057e-05 | 1.78695e-06 | 2.43488e-07 | 1(Win) | true |
| simdjson (stage-1) | 13604.2 | 0.0195134 | 1375.25ms | 94653 | 4890 | 8197.85 | 6635.32 | 0.00117983 | 0.380658 | 1.81521 | 0.0772084 | 2.09138e-05 | 1.3676e-06 | 1.05865e-07 | 2(Loss) | true |
