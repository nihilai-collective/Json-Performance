
----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 2137.43 | 0.285357 | 210.361ms | 4630 | 2560 | 88959.5 | 2065.8 | 0.231817 | 1(Win) | true |
| Glaze | 1986.23 | 0.300331 | 233.165ms | 4630 | 4890 | 217978 | 2223.06 | 1.0344 | 2(Loss) | true |
| Jsonifier | 1908.67 | 0.621578 | 236.074ms | 4630 | 1280 | 264669 | 2313.4 | 0.831619 | 3(Loss) | true |
