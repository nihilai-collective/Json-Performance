
----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 23127.7 | 0.0368152 | 455.659ms | 108313 | 80 | 216.294 | 4466.31 | 0.0534272 | 0.106411 | 1(Win) | true |
| simdjson (reflection) | 14422.6 | 0.0380476 | 725.388ms | 108313 | 40 | 297.023 | 7162.05 | 0.260612 | 0.171043 | 2(Loss) | true |
| Glaze | 2794.49 | 0.0940697 | 3800.04ms | 108313 | 1280 | 1.54763e+06 | 36963.9 | 0.0837348 | 0.885349 | 3(Loss) | true |
