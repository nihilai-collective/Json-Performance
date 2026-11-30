
----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 607.405 | 0.0986998 | 207.894ms | 1313 | 4890 | 20244.8 | 2061.51 | 0.0667671 | 4.95748 | 1(Win) | true |
| Glaze | 150.722 | 0.213807 | 834.453ms | 1313 | 4890 | 1.54287e+06 | 8307.85 | 0.0211396 | 20.107 | 2(Loss) | true |
