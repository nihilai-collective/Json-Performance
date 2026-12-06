
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2424.95 | 0.0674543 | 3777.77ms | 83958 | 2560 | 1.26992e+06 | 33018.6 | 0.00484599 | 1(Win) | true |
| Jsonifier | 2348.27 | 0.405998 | 3815.8ms | 83958 | 320 | 6.13231e+06 | 34096.8 | 0.792224 | 2(Loss) | true |
| Glaze | 2256.16 | 0.13972 | 4229.39ms | 83958 | 2560 | 6.29417e+06 | 35488.8 | 1.39425 | 3(Loss) | true |
| simdjson (reflection) | 1803.39 | 0.0654291 | 4942.71ms | 83958 | 4890 | 4.12662e+06 | 44398.8 | 0.0365653 | 4(Loss) | true |
| simdjson (ondemand) | 1717.33 | 0.0731471 | 5150.26ms | 83958 | 2560 | 2.97748e+06 | 46623.8 | 0.121115 | 5(Loss) | true |
