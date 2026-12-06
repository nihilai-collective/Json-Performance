
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1516.69 | 0.0134866 | 6675.98ms | 94653 | 4890 | 315060 | 59516.7 | 0.0851248 | 3.33824 | 15.0487 | 2.86809 | 0.00916844 | 1.47001e-05 | 9.83465e-06 | 1(Win) | true |
| simdjson (ondemand) | 1237.62 | 0.0402368 | 7995.36ms | 94653 | 320 | 275606 | 72936.7 | 0.15609 | 4.08521 | 15.8845 | 3.11938 | 0.0111953 | 1.0862e-05 | 6.6691e-06 | 2(Loss) | true |
