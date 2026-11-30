
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2322.05 | 0.0317124 | 5885.15ms | 94653 | 4890 | 743173 | 38874.3 | 0.0661613 | 2.1755 | 10.4666 | 1.94129 | 0.00576922 | 1.86258e-05 | 1.19217e-05 | 1(Win) | true |
| simdjson (ondemand) | 1695.86 | 0.0335474 | 7312.14ms | 94653 | 2560 | 816292 | 53228.5 | 0.0377613 | 2.98358 | 12.078 | 2.23745 | 0.00816401 | 1.69946e-05 | 9.27731e-06 | 2(Loss) | true |
