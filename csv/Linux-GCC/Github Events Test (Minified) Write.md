
----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13434.7 | 0.151227 | 1153.75ms | 58581 | 40 | 1581.89 | 4158.43 | 0.0623621 | 0.373666 | 1.10321 | 0.16729 | 5.03576e-05 | 8.10843e-06 | 2.1338e-06 | 1(Win) | true |
| simdjson (reflection) | 11403.2 | 0.0908498 | 1241.17ms | 58581 | 160 | 3169.78 | 4899.26 | 0.0278026 | 0.447208 | 1.48222 | 0.20761 | 2.6139e-05 | 5.12111e-06 | 1.38697e-06 | 2(Loss) | true |
| Glaze | 6903.72 | 0.0861661 | 1555.26ms | 58581 | 2560 | 124469 | 8092.33 | 0.0368057 | 0.728309 | 2.43654 | 0.371213 | 4.91574e-05 | 2.65058e-05 | 1.45165e-05 | 3(Loss) | true |
