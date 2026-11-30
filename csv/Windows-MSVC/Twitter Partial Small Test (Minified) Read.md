
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5031.19 | 0.192309 | 57.3844ms | 2889 | 2560 | 2839.18 | 547.617 | 0.489779 | 0.584069 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5017.94 | 0.364658 | 57.3245ms | 2889 | 640 | 2565.63 | 549.062 | 0.227144 | 0.585816 | 1(Tie) | true |
| simdjson (ondemand) | 3942.99 | 0.310497 | 72.3361ms | 2889 | 160 | 753.145 | 698.75 | 0 | 0.75212 | 3(Loss) | true |
| Glaze | 2972.53 | 0.135322 | 97.5146ms | 2889 | 1280 | 2013.68 | 926.875 | 0.252228 | 1.00259 | 4(Loss) | true |
