
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16730.2 | 0.0408738 | 1258.72ms | 94653 | 80 | 389.088 | 5395.52 | 0.0700144 | 0.31017 | 1.75871 | 0.117756 | 2.12619e-05 | 2.3771e-06 | 5.28245e-07 | 1(Win) | true |
| simdjson (stage-1) | 13550.6 | 0.0556568 | 1382.49ms | 94653 | 30 | 412.392 | 6661.57 | 0.0115075 | 0.382674 | 1.81521 | 0.0772083 | 4.47248e-05 | 1.65517e-05 | 1.09171e-05 | 2(Loss) | true |
