
----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10091.6 | 0.387953 | 734.762ms | 1996 | 40 | 21.4199 | 188.625 | 0.0926907 | 0.622958 | 1.34519 | 0.207415 | 0.000601202 | 6.26253e-05 | 1.25251e-05 | 1(Win) | true |
| simdjson (reflection) | 7442.63 | 0.126544 | 742.377ms | 1996 | 640 | 67.0398 | 255.761 | 0.0519554 | 0.805641 | 1.70541 | 0.231463 | 0.000501002 | 4.46205e-05 | 6.26253e-06 | 2(Loss) | true |
| Glaze | 5834.68 | 0.270996 | 747.297ms | 1996 | 2560 | 2001.02 | 326.245 | 0.0919201 | 0.991484 | 2.96042 | 0.462926 | 0.000502372 | 0.000129556 | 6.39952e-05 | 3(Loss) | true |
