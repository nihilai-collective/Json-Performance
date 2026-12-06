
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11288.2 | 0.0393483 | 1636.01ms | 108313 | 1280 | 16594.8 | 9150.72 | 0.0110379 | 0.45833 | 2.45385 | 0.17937 | 2.79139e-05 | 3.4694e-06 | 1.44979e-06 | 1(Win) | true |
| simdjson (stage-1) | 10084.1 | 0.0610309 | 1745.84ms | 108313 | 640 | 25012.9 | 10243.4 | 0.0568795 | 0.512551 | 2.45756 | 0.108907 | 4.82254e-05 | 2.04846e-06 | 8.65547e-07 | 2(Loss) | true |
