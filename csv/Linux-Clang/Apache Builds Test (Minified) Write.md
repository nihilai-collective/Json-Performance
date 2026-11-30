
----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15188.4 | 0.0934831 | 1329.94ms | 94653 | 30 | 926.047 | 5943.23 | 0.128273 | 0.328989 | 1.29682 | 0.184104 | 9.75493e-05 | 8.09976e-06 | 3.16947e-06 | 1(Win) | true |
| Glaze | 5354.77 | 0.0471725 | 2435.98ms | 94653 | 4890 | 309225 | 16857.5 | 0.427785 | 0.93914 | 4.37708 | 0.666942 | 0.00013436 | 9.37446e-06 | 4.35775e-06 | 2(Loss) | true |
