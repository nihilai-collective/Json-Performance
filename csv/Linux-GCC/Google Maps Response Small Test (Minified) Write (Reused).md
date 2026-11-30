
----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13320.9 | 0.06151 | 34.3701ms | 4390 | 640 | 23.9185 | 314.291 | 0.127109 | 0.16988 | 1(Win) | true |
| simdjson (reflection) | 11050.9 | 0.123441 | 52.1349ms | 4390 | 80 | 17.4962 | 378.85 | 0.0527635 | 0.208383 | 2(Loss) | true |
| Glaze | 4012.84 | 0.0632861 | 107.587ms | 4390 | 320 | 139.506 | 1043.31 | 0.0667501 | 0.600686 | 3(Loss) | true |
