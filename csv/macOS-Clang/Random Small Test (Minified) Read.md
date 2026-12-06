
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1483.78 | 0.126507 | 330.141ms | 5094 | 4890 | 83891.3 | 3274.08 | 0.0498133 | 1(Win) | true |
| Jsonifier (two-stage) | 1183.04 | 0.0882601 | 416.401ms | 5094 | 40 | 525.42 | 4106.38 | 0.0501002 | 2(Loss) | true |
| Glaze | 904.13 | 0.230163 | 536.942ms | 5094 | 640 | 97882.8 | 5373.14 | 0.0544962 | 3(Loss) | true |
| simdjson (ondemand) | 661.133 | 0.11221 | 807.262ms | 5094 | 1280 | 87019 | 7348.02 | 0.0981776 | 4(Loss) | true |
