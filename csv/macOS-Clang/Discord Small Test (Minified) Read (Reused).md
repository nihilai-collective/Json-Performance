
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2664.6 | 0.229721 | 191.229ms | 4857 | 1280 | 20411.9 | 1738.35 | 0.0238137 | 1(Win) | true |
| Jsonifier (two-stage) | 1990.48 | 0.0573534 | 248.752ms | 4857 | 320 | 570.019 | 2327.07 | 0.0110129 | 2(Loss) | true |
| Glaze | 1864.85 | 0.264708 | 279.146ms | 4857 | 80 | 3458.37 | 2483.84 | 0.272522 | 3(Loss) | true |
| simdjson (ondemand) | 728.264 | 0.143712 | 684.247ms | 4857 | 40 | 3341.97 | 6360.32 | 0.314255 | 4(Loss) | true |
