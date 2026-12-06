
----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5712.39 | 0.878458 | 253.623ms | 14795 | 640 | 301312 | 2470 | 0.701239 | 1(Win) | true |
| Glaze | 3322.25 | 0.229728 | 432.158ms | 14795 | 2560 | 243688 | 4247 | 0.288089 | 2(Loss) | true |
| simdjson (reflection) | 337.848 | 0.211722 | 4411.82ms | 14795 | 160 | 1.25094e+06 | 41763.2 | 0.0306584 | 3(Loss) | true |
