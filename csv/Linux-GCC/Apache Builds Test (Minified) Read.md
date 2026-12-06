
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16806.6 | 0.0259399 | 1252.75ms | 94653 | 2560 | 4969.22 | 5371 | 0.0129619 | 0.30863 | 1.6682 | 0.102152 | 2.27765e-05 | 2.38123e-06 | 1.6095e-07 | 1(Win) | true |
| simdjson (stage-1) | 13950.4 | 0.0313311 | 1360.8ms | 94653 | 1280 | 5260.86 | 6470.64 | 0.00647195 | 0.371659 | 2.01526 | 0.0771661 | 3.12738e-05 | 1.34537e-06 | 2.47615e-08 | 2(Loss) | true |
