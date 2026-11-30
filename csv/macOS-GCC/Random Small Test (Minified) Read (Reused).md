
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1659.61 | 0.526727 | 412.615ms | 5094 | 1280 | 304288 | 2927.2 | 0.329038 | 1(Win) | true |
| Jsonifier (two-stage) | 1393.42 | 1.2706 | 495.491ms | 5094 | 160 | 313973 | 3486.4 | 0.0459137 | 2(Loss) | true |
| simdjson (reflection) | 995.278 | 1.20424 | 638.587ms | 5094 | 30 | 103652 | 4881.07 | 0.350877 | 3(Loss) | true |
| Glaze | 943.579 | 0.425344 | 637.035ms | 5094 | 2560 | 1.22767e+06 | 5148.5 | 0.45437 | 4(Loss) | true |
| simdjson (ondemand) | 762.377 | 0.436631 | 745.264ms | 5094 | 2560 | 1.98175e+06 | 6372.2 | 0.169199 | 5(Loss) | true |
