
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1724.49 | 0.0204744 | 6904.93ms | 108313 | 4890 | 735474 | 59898.9 | 0.00673887 | 2.95183 | 13.9247 | 2.59972 | 0.00320862 | 1.50042e-05 | 8.89832e-06 | 1(Win) | true |
| simdjson (ondemand) | 1570.6 | 0.0579883 | 7535.4ms | 108313 | 1280 | 1.86176e+06 | 65768.3 | 0.139447 | 3.25122 | 15.6929 | 2.27328 | 0.00588006 | 4.25489e-05 | 3.54946e-05 | 2(Loss) | true |
