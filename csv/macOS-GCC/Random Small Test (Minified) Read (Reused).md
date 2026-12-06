
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1846.28 | 0.295622 | 361.2ms | 5094 | 4890 | 295873 | 2631.25 | 0.318377 | 1(Win) | true |
| Jsonifier (two-stage) | 1451.54 | 0.618232 | 433.046ms | 5094 | 640 | 273995 | 3346.8 | 0.299688 | 2(Loss) | true |
| Glaze | 1147.6 | 0.447681 | 529.461ms | 5094 | 640 | 229855 | 4233.2 | 0.198826 | 3(Loss) | true |
| simdjson (reflection) | 1085.64 | 0.347592 | 571.822ms | 5094 | 1280 | 309668 | 4474.8 | 0.356284 | 4(Loss) | true |
| simdjson (ondemand) | 949.945 | 0.164829 | 613.569ms | 5094 | 2560 | 181897 | 5114 | 0.00782228 | 5(Loss) | true |
