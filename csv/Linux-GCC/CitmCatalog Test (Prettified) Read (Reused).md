
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 4564.13 | 0.0487765 | 7031.38ms | 1151920 | 1280 | 1.76425e+07 | 240694 | 0.988671 | 0.542364 | 1(Win) | true |
| Jsonifier | 3996.13 | 0.135346 | 7834.04ms | 1151920 | 320 | 4.43004e+07 | 274905 | 0.0736226 | 0.619476 | 2(Loss) | true |
| simdjson (ondemand) | 3657.55 | 0.130702 | 8488.67ms | 1151920 | 80 | 1.23287e+07 | 300353 | 0.188248 | 0.676824 | 3(Loss) | true |
| simdjson (reflection) | 3601.96 | 0.0872429 | 8663.11ms | 1151920 | 640 | 4.53113e+07 | 304988 | 0.255577 | 0.687256 | 4(Loss) | true |
| Glaze | 2796.59 | 0.169556 | 5546.6ms | 1151920 | 160 | 7.09801e+07 | 392821 | 0.318421 | 0.885206 | 5(Loss) | true |
