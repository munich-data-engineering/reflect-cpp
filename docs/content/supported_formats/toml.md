---
breadcrumbs: true
---

# TOML

For TOML support, you must also include the header `<rfl/toml.hpp>` and include the [toml++](https://github.com/marzer/tomlplusplus) library.
Furthermore, when compiling reflect-cpp, you need to pass `-DREFLECTCPP_TOML=ON` to cmake. If you are using vcpkg or Conan, there
should be an appropriate feature (vcpkg) or option (Conan) that will abstract this away for you.


## Reading and writing

Suppose you have a struct like this:

```cpp
struct Person {
    rfl::Rename<"firstName", std::string> first_name;
    rfl::Rename<"lastName", std::string> last_name;
    rfl::Timestamp<"%Y-%m-%d"> birthday;
    std::vector<Person> children;
};
```

You can parse TOML strings like this:

```cpp
const rfl::Result<Person> result = rfl::toml::read<Person>(toml_string);
```

A `person` can be serialized like this:

```cpp
const auto person = Person{...};
const std::string toml_string = rfl::toml::write(person);
```

## Loading and saving

You can also load and save to disc using a very similar syntax:

```cpp
const rfl::Result<Person> result = rfl::toml::load<Person>("/path/to/file.toml");

const auto person = Person{...};
rfl::toml::save("/path/to/file.toml", person);
```

## Reading from and writing into streams

You can also read from and write into any `std::istream` and `std::ostream` respectively.

```cpp
const rfl::Result<Person> result = rfl::toml::read<Person>(my_istream);

const auto person = Person{...};
rfl::toml::write(person, my_ostream);
```

Note that `std::cout` is also an ostream, so this works as well:

```cpp
rfl::toml::write(person, std::cout) << std::endl;
```

## Native dates and times

TOML has native date and time types. You can read and write them using the types provided by toml++:

| C++ type          | TOML type                           | Example                                              |
|-------------------|-------------------------------------|------------------------------------------------------|
| `toml::date`      | Local Date                          | `1987-04-19`                                         |
| `toml::time`      | Local Time                          | `08:30:00`                                           |
| `toml::date_time` | Local Date-Time or Offset Date-Time | `1987-04-19T08:30:00` or `1987-04-19T08:30:00+08:00` |

```cpp
struct Event {
    std::string name;
    toml::date day;
    toml::time start;
};

const auto event = Event{.name = "Birthday party",
                         .day = toml::date{1987, 4, 19},
                         .start = toml::time{8, 30, 0}};

const std::string toml_string = rfl::toml::write(event);
```

This results in the following TOML document:

```toml
day = 1987-04-19
name = 'Birthday party'
start = 08:30:00
```

These types are only supported by the TOML format. If the same struct must also be serialized to
other formats, such as JSON, use [`rfl::Timestamp`](../timestamps.md) instead. Note that
`rfl::Timestamp` is represented as a string in TOML, so it cannot read native TOML dates and times.

If you use the [`rfl::DefaultIfMissing`](../processors.md) processor, give your `toml::date` and `toml::date_time`
fields a default value, because a missing field would otherwise be set to `0000-00-00`, which is not a valid TOML date.

## Custom constructors

One of the great things about C++ is that it gives you control over
when and how you code is compiled.

For large and complex systems of structs, it is often a good idea to split up
your code into smaller compilation units. You can do so using custom constructors.

For the TOML format, these must be a static function on your struct or class called
`from_toml_obj` that take a `rfl::toml::Reader::InputVarType` as input and return
the class or the class wrapped in `rfl::Result`.

In your header file you can write something like this:

```cpp
struct Person {
    rfl::Rename<"firstName", std::string> first_name;
    rfl::Rename<"lastName", std::string> last_name;
    rfl::Timestamp<"%Y-%m-%d"> birthday;

    using TOMLVar = typename rfl::toml::Reader::InputVarType;
    static rfl::Result<Person> from_toml_obj(const TOMLVar& _obj);
};
```

And in your source file, you implement `from_toml_obj` as follows:

```cpp
rfl::Result<Person> Person::from_toml_obj(const TOMLVar& _obj) {
    const auto from_nt = [](auto&& _nt) {
        return rfl::from_named_tuple<Person>(std::move(_nt));
    };
    return rfl::toml::read<rfl::named_tuple_t<Person>>(_obj)
        .transform(from_nt);
}
```

This will force the compiler to only compile the TOML parsing when the
source file is compiled.

