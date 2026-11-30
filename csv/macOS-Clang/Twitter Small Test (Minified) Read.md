
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2393.46 | 0.0925521 | 118.59ms | 2889 | 4890 | 5550.42 | 1151.12 | 0.157754 | 1(Win) | true |
| Jsonifier (two-stage) | 1931.16 | 0.0766651 | 147.425ms | 2889 | 320 | 382.829 | 1426.69 | 0.2493 | 2(Loss) | true |
| Glaze | 1879.66 | 0.138045 | 149.907ms | 2889 | 160 | 655.09 | 1465.78 | 0.01322 | 3(Loss) | true |
| simdjson (ondemand) | 841.278 | 0.138649 | 330.713ms | 2889 | 80 | 1649.44 | 3274.97 | 0.381606 | 4(Loss) | true |
