
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16272 | 0.037656 | 1449.88ms | 124597 | 4890 | 36975.1 | 7302.41 | 0.0366744 | 0.316839 | 1.74552 | 0.103694 | 2.32373e-05 | 1.1965e-06 | 1.19814e-07 | 1(Win) | true |
| simdjson (stage-1) | 14725.6 | 0.0129838 | 1526.33ms | 124597 | 160 | 175.628 | 8069.29 | 0.020762 | 0.351633 | 1.64961 | 0.0692794 | 2.41779e-05 | 1.20388e-06 | 0 | 2(Loss) | true |
