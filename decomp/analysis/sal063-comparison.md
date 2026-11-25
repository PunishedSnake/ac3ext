# Comparative naming and translation evidence

[Upstream revision](https://github.com/sal063/AC3-decomp/tree/31f7019b7a9ce3a1ad31339be7431b6a6e199449). Its Windows/Vulkan port documents Team NEMO support. Our Japanese and LWT discs remain the reference inputs.

Counting Game methods in engine/sim/game/**/*.cpp with a literal cover(address) as the first statement and intersecting the addresses with our Japanese function_names.tsv gives:

| Image | Address hits | Currently unnamed hits |
| --- | ---: | ---: |
| Loader | 0 | 0 |
| Resident | 1405 | 1327 |
| Overlay 1 | 263 | 263 |
| Overlay 2 | 615 | 615 |
| Overlay 3 | 20 | 19 |
| Overlay 4 | 18 | 0 |

These are 2,224 leads among 3,095 unnamed entries. Multiple methods can claim one entry, and overlays reuse RAM. Verify image identity, data references, return register and effects before promoting any alias.

* In mission.cpp the original 8005697C is music playback. The selector table, sentinel, cancellation and masked stream comparison agree with our selector probe. Upstream uses a void method, whereas our tests confirm a returned selector. LWT redirects command 37h to 80025178, including its state-30 override. Command 38h retains the original. The identity of state 30 still needs a writer trace.
* hud.cpp and gmv.cpp both annotate 8002D3F4 with face processing. The three high packed display IDs should be investigated as face/portrait controls. ai_sound.cpp identifies 80041920 as subtitle opening. Our listing confirms its line-minus-one atlas selection and state at 800C7170. Exact lines still need visual confirmation.
* Upstream labels 80057CC4 as the movie subtitle-load completion callback. Our listing clears a busy flag, and 80057CD0 requests a table-selected resource. This gives 52X a concrete loader to trace; the movie ID, available subtitle resource and timing remain unverified.
* The upstream name for 8011E474 identifies the credits. Our overlay 3 already establishes a scrolling draw list and the LWT threshold change from -49 to -112. Check the translated credits for clipping.

No upstream implementation was copied. GitHub reports no repository license at the reviewed revision.

## Bug fixes reported in the LWT release notes

Hifu supplied the release-note excerpt identifying two player-visible changes.

| Feature | Documented behavior | Evidence still needed |
| --- | --- | --- |
| Mission music | M27 and M29 each play their intended soundtrack. | Trace command 0x37 in each mission on Japanese and LWT builds. Record the requested selector, returned selector and resolved audio resource. The state-30 (0x1E) override at 0x80025178 is a candidate explanation. Its relationship to each mission remains open. |
| Search articles | An article displays an image whenever at least one non-generic image is available. | Compare the same affected article in both builds and trace its image references. Whether the change is in article data, selection logic, or both remains open. |

The notes do not name the tracks, describe a direct swap, or specify how Search behaves when every available image is generic.
