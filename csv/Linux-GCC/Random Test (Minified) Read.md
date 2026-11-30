
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1377 | 0.103448 | 7472.03ms | 409725 | 160 | 1.37874e+07 | 283764 | 0.00393828 | 3.66577 | 17.056 | 3.35343 | 0.00893566 | 0.0207644 | 8.00689e-05 | 1(Win) | true |
| simdjson (ondemand) | 1038.15 | 0.0323829 | 9819.59ms | 409725 | 1280 | 1.90155e+07 | 376386 | 0.0817783 | 4.85929 | 19.8888 | 3.76783 | 0.0139667 | 0.0375034 | 6.86379e-05 | 2(Loss) | true |
