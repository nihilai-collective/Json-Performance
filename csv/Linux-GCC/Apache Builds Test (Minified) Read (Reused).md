
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2192.47 | 0.016321 | 6123.93ms | 94653 | 4890 | 220803 | 41171.9 | 0.0444549 | 2.31188 | 11.2722 | 2.00328 | 0.00542522 | 9.55595e-06 | 4.55436e-06 | 1(Win) | true |
| simdjson (ondemand) | 1648.26 | 0.0321262 | 7434.68ms | 94653 | 4890 | 1.51371e+06 | 54765.6 | 0.0591396 | 3.07593 | 12.1293 | 2.26082 | 0.00800218 | 1.23949e-05 | 7.8297e-06 | 2(Loss) | true |
