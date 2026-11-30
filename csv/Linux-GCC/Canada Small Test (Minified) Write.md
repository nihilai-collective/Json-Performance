
----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1502.14 | 0.345974 | 300.872ms | 4630 | 1280 | 132385 | 2939.48 | 0.135891 | 1.63285 | 1(Win) | true |
| Glaze | 1357.41 | 0.100676 | 330.608ms | 4630 | 30 | 321.748 | 3252.9 | 0.122816 | 1.8093 | 2(Loss) | true |
| simdjson (reflection) | 1290.92 | 0.0479705 | 357.616ms | 4630 | 40 | 107.69 | 3420.45 | 0.165882 | 1.90336 | 3(Loss) | true |
