
----
### Instruments Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 635.816 | 0.0213605 | 8676.99ms | 108313 | 2560 | 3.08291e+06 | 162461 | 0.0120827 | 7.94519 | 36.7209 | 7.35266 | 0.0118189 | 3.7471e-05 | 2.23023e-05 | 1(Win) | true |
| simdjson (ondemand) | 243.186 | 0.054566 | 5495.24ms | 108313 | 640 | 3.43801e+07 | 424758 | 0.0662311 | 20.7631 | 99.8839 | 18.0625 | 0.0738274 | 0.000149047 | 0.000113819 | 2(Loss) | true |
