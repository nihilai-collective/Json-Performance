
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11235.9 | 0.0808244 | 1649.49ms | 108313 | 640 | 35335.5 | 9193.34 | 0.0355343 | 0.459359 | 2.47339 | 0.179369 | 2.00518e-05 | 4.09692e-06 | 2.69762e-06 | 1(Win) | true |
| simdjson (stage-1) | 9918.31 | 0.0263436 | 1758.29ms | 108313 | 2560 | 19269.7 | 10414.6 | 0.273157 | 0.515303 | 2.45756 | 0.108907 | 3.15672e-05 | 1.58323e-06 | 2.01961e-07 | 2(Loss) | true |
