
----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18609.2 | 1.24714 | 61.1359ms | 11521 | 4890 | 265135 | 590.423 | 0.806369 | 1(Win) | true |
| Glaze | 2924.47 | 0.24571 | 381.971ms | 11521 | 4890 | 416718 | 3757.02 | 0.51839 | 2(Loss) | true |
| simdjson (reflection) | 280.133 | 0.371545 | 3980.03ms | 11521 | 1280 | 2.71821e+07 | 39221.6 | 0.00305945 | 3(Loss) | true |
