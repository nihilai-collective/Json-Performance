
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 2063.39 | 0.766897 | 101.502ms | 1691 | 4890 | 175674 | 781.559 | 1.93738 | 1(Win) | true |
| Jsonifier | 1954.27 | 1.85046 | 100.652ms | 1691 | 640 | 149230 | 825.2 | 1.48042 | 2(Loss) | true |
| Jsonifier (two-stage) | 1836.33 | 1.17454 | 111.07ms | 1691 | 1280 | 136186 | 878.2 | 0.204545 | 3(Loss) | true |
| simdjson (ondemand) | 1549.3 | 0.431424 | 124.898ms | 1691 | 2560 | 51625.8 | 1040.9 | 0.0288295 | 4(Loss) | true |
| simdjson (reflection) | 1401.34 | 0.6462 | 138.677ms | 1691 | 2560 | 141571 | 1150.8 | 0.0869716 | 5(Loss) | true |
