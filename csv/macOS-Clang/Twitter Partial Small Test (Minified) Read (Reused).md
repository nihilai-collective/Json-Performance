
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 4478.79 | 0.0572337 | 66.9919ms | 2889 | 2560 | 317.334 | 615.158 | 0.160777 | 1(Win) | true |
| Jsonifier | 4470.19 | 0.0414205 | 67.0272ms | 2889 | 4890 | 318.701 | 616.342 | 0.0786031 | 2(Loss) | true |
| simdjson (ondemand) | 3803.27 | 0.0792958 | 77.1619ms | 2889 | 1280 | 422.367 | 724.42 | 0.233164 | 3(Loss) | true |
| Glaze | 2307.28 | 0.0493109 | 125.375ms | 2889 | 1280 | 443.802 | 1194.12 | 0.0271439 | 4(Loss) | true |
