
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2164.46 | 0.139942 | 227.816ms | 4857 | 4890 | 43857.2 | 2140.02 | 0.368518 | 1(Win) | true |
| Jsonifier (two-stage) | 1590.96 | 0.0768919 | 296.105ms | 4857 | 160 | 801.858 | 2911.44 | 0.106805 | 2(Loss) | true |
| Glaze | 1355.68 | 0.176293 | 343.957ms | 4857 | 2560 | 92883.1 | 3416.74 | 0.00652763 | 3(Loss) | true |
| simdjson (ondemand) | 640.999 | 0.0887263 | 725.688ms | 4857 | 4890 | 201018 | 7226.21 | 0.109753 | 4(Loss) | true |
