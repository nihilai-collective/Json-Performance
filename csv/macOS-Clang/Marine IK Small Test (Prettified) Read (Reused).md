
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2480.31 | 0.097994 | 852.98ms | 18245 | 4890 | 231091 | 7015.16 | 0.0267331 | 1(Win) | true |
| Jsonifier | 2444.47 | 0.0975856 | 928.879ms | 18245 | 30 | 1447.48 | 7118.03 | 0.0196645 | 2(Loss) | true |
| Glaze | 1370.23 | 0.117321 | 1555.57ms | 18245 | 30 | 6658.53 | 12698.5 | 0.0123359 | 3(Loss) | true |
| simdjson (ondemand) | 1361.58 | 0.0588448 | 1435.56ms | 18245 | 30 | 1696.44 | 12779.1 | 0.0659496 | 4(Loss) | true |
