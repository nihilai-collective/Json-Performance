
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16204.3 | 0.0343888 | 1450.64ms | 124597 | 4890 | 31095.5 | 7332.92 | 0.138914 | 0.31823 | 1.74942 | 0.103694 | 2.01418e-05 | 1.27199e-06 | 2.41269e-07 | 1(Win) | true |
| simdjson (stage-1) | 14681 | 0.0954685 | 1517.98ms | 124597 | 80 | 4776.53 | 8093.77 | 0.0645975 | 0.3509 | 1.64961 | 0.0692794 | 1.56505e-05 | 6.52102e-06 | 5.01617e-06 | 2(Loss) | true |
