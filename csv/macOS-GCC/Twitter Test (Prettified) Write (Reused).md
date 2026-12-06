
----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18206.8 | 0.0667452 | 3802.75ms | 716365 | 4890 | 3.06727e+06 | 37523.3 | 0.0455035 | 1(Win) | true |
| Glaze | 4620.12 | 0.0600871 | 7859.14ms | 716365 | 2560 | 2.02099e+07 | 147870 | 0.0709577 | 2(Loss) | true |
| simdjson (reflection) | 436.807 | 0.104807 | 10043ms | 716365 | 320 | 8.59838e+08 | 1.56403e+06 | 0.0119194 | 3(Loss) | true |
