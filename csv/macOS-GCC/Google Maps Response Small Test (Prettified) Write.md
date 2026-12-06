
----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 22589 | 1.4778 | 51.4491ms | 11521 | 4890 | 252655 | 486.4 | 0.0616396 | 1(Win) | true |
| Glaze | 2864.85 | 0.479662 | 391.185ms | 11521 | 640 | 216584 | 3835.2 | 0.313873 | 2(Loss) | true |
| simdjson (reflection) | 336.321 | 0.074538 | 3326.62ms | 11521 | 2560 | 1.51799e+06 | 32669 | 0.00979618 | 3(Loss) | true |
