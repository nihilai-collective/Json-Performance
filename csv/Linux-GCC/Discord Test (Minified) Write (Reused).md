
----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13985.5 | 0.127173 | 1132.46ms | 56369 | 160 | 3823.23 | 3843.81 | 0.0320218 | 0.365891 | 1.35912 | 0.219021 | 0.0002834 | 9.53538e-06 | 2.88279e-06 | 1(Win) | true |
| simdjson (reflection) | 13398.1 | 0.0341463 | 1139.37ms | 56369 | 2560 | 4805.29 | 4012.33 | 0.0285335 | 0.381019 | 1.66689 | 0.266122 | 0.000194484 | 1.0658e-05 | 4.01234e-06 | 2(Loss) | true |
| Glaze | 7183.74 | 0.0395879 | 1535.69ms | 56369 | 4890 | 42915.4 | 7483.24 | 0.0845655 | 0.703024 | 2.97538 | 0.448722 | 4.77245e-05 | 6.59908e-06 | 1.82481e-06 | 3(Loss) | true |
