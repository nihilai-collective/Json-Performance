
----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15723 | 0.0695862 | 1321.51ms | 94653 | 1280 | 20429.5 | 5741.17 | 0.0557339 | 0.321959 | 1.29137 | 0.1829 | 3.89663e-05 | 6.7929e-06 | 2.70726e-06 | 1(Win) | true |
| Glaze | 6004.77 | 0.0558888 | 2238.38ms | 94653 | 4890 | 345171 | 15032.7 | 0.0369214 | 0.830368 | 4.32645 | 0.655341 | 8.0222e-05 | 6.81858e-06 | 3.16515e-06 | 2(Loss) | true |
