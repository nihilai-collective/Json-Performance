
----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18283 | 0.0362194 | 591.434ms | 108313 | 40 | 167.497 | 5649.8 | 0.0365661 | 0.134778 | 1(Win) | true |
| simdjson (reflection) | 14551.9 | 0.157791 | 730.983ms | 108313 | 30 | 3763.63 | 7098.4 | 0.0893017 | 0.169487 | 2(Loss) | true |
| Glaze | 2669.3 | 0.325476 | 3936.92ms | 108313 | 160 | 2.5382e+06 | 38697.6 | 1.03931 | 0.926876 | 3(Loss) | true |
