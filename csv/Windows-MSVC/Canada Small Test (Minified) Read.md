
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 622.76 | 0.0844723 | 711.589ms | 4630 | 2560 | 91831.1 | 7090.23 | 0.00550903 | 4.86749 | 1(Win) | true |
| Jsonifier (two-stage) | 575.106 | 0.092755 | 769.565ms | 4630 | 4890 | 247999 | 7677.73 | 0.219197 | 5.27112 | 2(Loss) | true |
| simdjson (ondemand) | 355.428 | 0.0573182 | 1245.41ms | 4630 | 2560 | 129803 | 12423.1 | 0.132829 | 8.53558 | 3(Loss) | true |
| Glaze | 338.018 | 0.0813124 | 1311.15ms | 4630 | 1280 | 144413 | 13063 | 0.0550522 | 8.97688 | 4(Loss) | true |
