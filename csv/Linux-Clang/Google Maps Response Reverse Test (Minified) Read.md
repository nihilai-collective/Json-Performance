
----
### Google Maps Response Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 799.58 | 0.0257614 | 2143.14ms | 11812 | 1280 | 16860.6 | 14088.4 | 0.125527 | 6.44334 | 29.4333 | 5.96978 | 0.0146204 | 6.03862e-05 | 2.62577e-05 | 1(Win) | true |
| simdjson (ondemand) | 702.845 | 0.0699652 | 2309.2ms | 11812 | 160 | 20119.3 | 16027.4 | 0.0405329 | 7.20975 | 33.1564 | 6.11979 | 0.0149371 | 1.37572e-05 | 5.29123e-07 | 2(Loss) | true |
