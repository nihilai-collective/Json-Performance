
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15756.5 | 0.0347574 | 3560.08ms | 466906 | 4890 | 471783 | 28259.9 | 0.0284246 | 0.320254 | 1.71062 | 0.11295 | 1.3829e-05 | 1.01263e-06 | 6.21942e-07 | 1(Win) | true |
| simdjson (stage-1) | 13949.4 | 0.0870423 | 3950.14ms | 466906 | 40 | 30879.2 | 31920.7 | 0.0202365 | 0.369487 | 1.74384 | 0.0739314 | 2.46302e-05 | 5.88984e-07 | 3.21264e-07 | 2(Loss) | true |
