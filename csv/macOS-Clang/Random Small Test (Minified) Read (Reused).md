
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1908.27 | 0.031655 | 328.147ms | 5094 | 640 | 415.625 | 2545.77 | 0.0303721 | 1(Win) | true |
| Jsonifier (two-stage) | 1419.48 | 0.0785962 | 413.156ms | 5094 | 4890 | 35380.9 | 3422.38 | 0.0648588 | 2(Loss) | true |
| Glaze | 997.547 | 0.331199 | 531.153ms | 5094 | 1280 | 332997 | 4869.96 | 0.146471 | 3(Loss) | true |
| simdjson (ondemand) | 782.389 | 0.100215 | 693.576ms | 5094 | 2560 | 99123 | 6209.21 | 0.125293 | 4(Loss) | true |
