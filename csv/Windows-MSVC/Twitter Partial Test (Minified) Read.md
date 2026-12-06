
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7386.1 | 0.081687 | 6089.06ms | 466906 | 4890 | 1.18589e+07 | 60285.7 | 0.629019 | 0.335004 | 1(Win) | true |
| Jsonifier (two-stage) | 7283.48 | 0.161197 | 6156.37ms | 466906 | 1280 | 1.2431e+07 | 61135.1 | 0.0917972 | 0.339708 | 2(Loss) | true |
| simdjson (ondemand) | 3254.15 | 0.496324 | 7100.39ms | 466906 | 30 | 1.38368e+07 | 136833 | 0.480023 | 0.760652 | 3(Loss) | true |
| Glaze | 2612.77 | 0.13266 | 8799.7ms | 466906 | 640 | 3.27126e+07 | 170423 | 0.695591 | 0.947376 | 4(Loss) | true |
