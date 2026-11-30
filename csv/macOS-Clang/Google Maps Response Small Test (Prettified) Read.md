
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2499.81 | 0.517277 | 360.497ms | 9378 | 30 | 10274.8 | 3577.7 | 1.93963 | 1(Win) | true |
| Jsonifier (two-stage) | 1804.12 | 1.6629 | 441.765ms | 9378 | 40 | 271820 | 4957.3 | 1.97618 | 2(Loss) | true |
| Glaze | 1689.39 | 0.119678 | 538.074ms | 9378 | 2560 | 102761 | 5293.95 | 0.0965698 | 3(Loss) | true |
| simdjson (ondemand) | 1452.82 | 0.77071 | 656.316ms | 9378 | 320 | 720320 | 6155.98 | 0.170195 | 4(Loss) | true |
