
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2208.87 | 0.391815 | 251.621ms | 4857 | 2560 | 172822 | 2097 | 0.313748 | 1(Win) | true |
| Glaze | 1940.02 | 0.622231 | 283.97ms | 4857 | 1280 | 282512 | 2387.6 | 0.417084 | 2(Loss) | true |
| Jsonifier (two-stage) | 1731.72 | 0.798171 | 343.484ms | 4857 | 640 | 291712 | 2674.8 | 2.52187 | 3(Loss) | true |
| simdjson (reflection) | 1207.37 | 0.272335 | 427.739ms | 4857 | 4890 | 533793 | 3836.44 | 1.41741 | 4(Loss) | true |
| simdjson (ondemand) | 1136.63 | 0.433976 | 474.392ms | 4857 | 640 | 200175 | 4075.2 | 0.507813 | 5(Loss) | true |
