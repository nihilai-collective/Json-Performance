
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 20374.8 | 0.0950812 | 2197.86ms | 461466 | 4890 | 2.0625e+06 | 21599.7 | 0.00314236 | 0.121362 | 1(Win) | true |
| simdjson (stage-1) | 18129.6 | 0.203084 | 2457.3ms | 461466 | 1280 | 3.11076e+06 | 24274.6 | 0.0472879 | 0.136398 | 2(Loss) | true |
