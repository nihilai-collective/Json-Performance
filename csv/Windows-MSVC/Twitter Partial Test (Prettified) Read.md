
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 8118.47 | 0.457486 | 7508.03ms | 631514 | 160 | 1.84287e+07 | 74183.8 | 0.258819 | 0.304774 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 8057.22 | 0.178808 | 7564.14ms | 631514 | 1280 | 2.28654e+07 | 74747.7 | 0.496406 | 0.30709 | 1(Tie) | true |
| simdjson (ondemand) | 3920.85 | 0.135616 | 7933.45ms | 631514 | 640 | 2.77721e+07 | 153604 | 0.480053 | 0.631287 | 3(Loss) | true |
| Glaze | 3213.38 | 0.144687 | 9898.98ms | 631514 | 640 | 4.70634e+07 | 187422 | 0.551502 | 0.77032 | 4(Loss) | true |
