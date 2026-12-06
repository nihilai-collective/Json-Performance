
----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 39906.5 | 0.0384791 | 521.316ms | 213963 | 40 | 154.846 | 5113.23 | 0.0683336 | 0.0617235 | 1(Win) | true |
| Glaze | 4107.06 | 0.0836936 | 4977.77ms | 213963 | 4890 | 8.4549e+06 | 49683 | 0.0128222 | 0.602507 | 2(Loss) | true |
| simdjson (reflection) | 522.469 | 0.18634 | 9826.1ms | 213963 | 160 | 8.47404e+07 | 390552 | 0.200233 | 4.7382 | 3(Loss) | true |
