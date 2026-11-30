
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1586.84 | 1.26423 | 78.016ms | 1213 | 2560 | 217444 | 729 | 0.829876 | 1(Win) | true |
| Glaze | 803.696 | 0.599046 | 152.259ms | 1213 | 4890 | 363553 | 1439.36 | 0.863786 | 2(Loss) | true |
| simdjson (reflection) | 707.778 | 0.452409 | 155.911ms | 1213 | 4890 | 267361 | 1634.42 | 1.65576 | 3(Loss) | true |
| simdjson (ondemand) | 287.134 | 0.403572 | 427.341ms | 1213 | 1280 | 338379 | 4028.8 | 0.750225 | 4(Loss) | true |
