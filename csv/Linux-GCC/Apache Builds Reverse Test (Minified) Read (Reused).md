
----
### Apache Builds Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1511.34 | 0.0177301 | 7969.93ms | 94653 | 4890 | 548373 | 59727.3 | 0.373594 | 3.35317 | 17.0219 | 3.30591 | 0.00710021 | 8.45625e-06 | 4.35991e-06 | 1(Win) | true |
| simdjson (ondemand) | 797.025 | 0.160802 | 6733.82ms | 94653 | 80 | 2.65337e+06 | 113256 | 0.0476138 | 6.34025 | 30.4386 | 6.22953 | 0.00993326 | 8.71605e-06 | 2.64123e-06 | 2(Loss) | true |
