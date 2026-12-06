
----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12408.3 | 2.83901 | 25.044ms | 2963 | 4890 | 204401 | 227.73 | 2.13577 | 1(Win) | true |
| simdjson (reflection) | 9319.71 | 4.2564 | 33.738ms | 2963 | 1280 | 213184 | 303.2 | 0.263158 | 2(Loss) | true |
| Glaze | 2886.35 | 1.05115 | 94.9678ms | 2963 | 1280 | 135553 | 979 | 1.42972 | 3(Loss) | true |
