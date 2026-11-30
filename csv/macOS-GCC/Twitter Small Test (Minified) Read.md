
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1927.83 | 0.583168 | 148.505ms | 2889 | 4890 | 339666 | 1429.15 | 0.312354 | 1(Win) | true |
| Jsonifier | 1868.92 | 0.985667 | 149.531ms | 2889 | 1280 | 270261 | 1474.2 | 1.61506 | 2(Loss) | true |
| Glaze | 1632.21 | 2.27527 | 164.53ms | 2889 | 160 | 236009 | 1688 | 1.21723 | 3(Loss) | true |
| simdjson (reflection) | 1300.22 | 0.577633 | 214.091ms | 2889 | 1280 | 191768 | 2119 | 0.293449 | 4(Loss) | true |
| simdjson (ondemand) | 1060.98 | 0.418876 | 273.325ms | 2889 | 2560 | 302892 | 2596.8 | 4.45213 | 5(Loss) | true |
