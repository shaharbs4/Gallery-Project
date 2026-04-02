#include "DatabaseAccess.h"

typedef std::vector<std::vector<std::string>> table;

int callback(void* data, int argc, char** argv, char**)
{
    auto* tableData = static_cast<table*>(data);
    std::vector<std::string> row;

	for (int i = 0; i < argc; i++)//read each column of the row, and push it to the row vector
        row.push_back(argv[i] ? argv[i] : "NULL");

    tableData->push_back(row);
    return 0;
}

// ctor
DatabaseAccess::DatabaseAccess(const std::string& dbFile)
    : m_db(nullptr), m_dbFile(dbFile) {
}

// dtor
DatabaseAccess::~DatabaseAccess()
{
    close();
}

bool DatabaseAccess::open()
{
    if (sqlite3_open(m_dbFile.c_str(), &m_db) != SQLITE_OK) 
    {
        std::cout << "Failed to open database!" << std::endl;
        return false;
    }

    char* errMsg = nullptr;

	sqlite3_exec(m_db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, &errMsg);// Enable foreign keys support

    int res;

	// Create tables if not exist
    res = sqlite3_exec(m_db,
        "CREATE TABLE IF NOT EXISTS USERS ("
        "ID INTEGER PRIMARY KEY,"
        "NAME TEXT NOT NULL);",
        nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        return false;

    res = sqlite3_exec(m_db,
        "CREATE TABLE IF NOT EXISTS ALBUMS ("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "NAME TEXT,"
        "CREATION_DATE TEXT,"
        "USER_ID INTEGER,"
        "FOREIGN KEY(USER_ID) REFERENCES USERS(ID) ON DELETE CASCADE);",
        nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        return false;

    res = sqlite3_exec(m_db,
        "CREATE TABLE IF NOT EXISTS PICTURES ("
        "ID INTEGER PRIMARY KEY,"
        "NAME TEXT,"
        "LOCATION TEXT,"
        "CREATION_DATE TEXT,"
        "ALBUM_ID INTEGER,"
        "FOREIGN KEY(ALBUM_ID) REFERENCES ALBUMS(ID) ON DELETE CASCADE);",
        nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        return false;

    res = sqlite3_exec(m_db,
        "CREATE TABLE IF NOT EXISTS TAGS ("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "PICTURE_ID INTEGER,"
        "USER_ID INTEGER,"
        "FOREIGN KEY(PICTURE_ID) REFERENCES PICTURES(ID) ON DELETE CASCADE,"
        "FOREIGN KEY(USER_ID) REFERENCES USERS(ID) ON DELETE CASCADE);",
        nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        return false;

    return true;
}

void DatabaseAccess::close()
{
    if (m_db)
    {
        sqlite3_close(m_db);
		m_db = nullptr;
    }
}

void DatabaseAccess::clear()
{
    char* errMsg = nullptr;

	// Clear all tables
    int res = sqlite3_exec(m_db, "DELETE FROM TAGS;", nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    res = sqlite3_exec(m_db, "DELETE FROM PICTURES;", nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    res = sqlite3_exec(m_db, "DELETE FROM ALBUMS;", nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    res = sqlite3_exec(m_db, "DELETE FROM USERS;", nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);
}

//user related
void DatabaseAccess::createUser(User& user)
{
    std::string sql =
        "INSERT INTO USERS VALUES (" +
        std::to_string(user.getId()) + ", '" +
        user.getName() + "');";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);
}

void DatabaseAccess::deleteUser(const User& user)
{
    std::string sql =
        "DELETE FROM USERS WHERE ID = " + std::to_string(user.getId()) + ";";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);
}

void DatabaseAccess::printUsers()
{
    table t;
    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, "SELECT * FROM USERS;", callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    if (t.empty())
        throw std::runtime_error("No users found");

	for (auto& row : t)//print each user
    {
        std::cout << "User ID: " << row[0]
            << " | Name: " << row[1]
            << std::endl;
    }
}

User DatabaseAccess::getUser(int userId)
{
    table t;

    std::string sql =
        "SELECT * FROM USERS WHERE ID = " + std::to_string(userId) + ";";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK || t.empty())
        throw std::runtime_error("User not found");

    return User(std::stoi(t[0][0]), t[0][1]);
}

bool DatabaseAccess::doesUserExists(int userId)
{
    table t;
    std::string sql =
        "SELECT * FROM USERS WHERE ID = " + std::to_string(userId) + ";";
    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    return !t.empty();
}

//album related
const std::list<Album> DatabaseAccess::getAlbums()
{
    std::list<Album> resList;
    table t;
    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, "SELECT * FROM ALBUMS;", callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

	for (const auto& r : t)//create an album for each row in the result, and push it to the result list
        resList.push_back(Album(std::stoi(r[3]), r[1], r[2]));

    return resList;
}

const std::list<Album> DatabaseAccess::getAlbumsOfUser(const User& user)
{
    std::list<Album> albums;
    table t;
    char* errMsg = nullptr;

    std::string sql =
        "SELECT * FROM ALBUMS WHERE USER_ID=" + std::to_string(user.getId()) + ";";

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

	for (auto& row : t)//create an album for each row in the result, and push it to the albums list
    {
        albums.push_back(Album(std::stoi(row[3]), row[1], row[2]));
    }

    return albums;
}

void DatabaseAccess::createAlbum(const Album& album)
{
    std::string sql =
        "INSERT INTO ALBUMS (NAME,CREATION_DATE,USER_ID) VALUES ('" +
        album.getName() + "','" +
        album.getCreationDate() + "'," +
        std::to_string(album.getOwnerId()) + ");";

    char* errMsg = nullptr;
    int res = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);
}

void DatabaseAccess::deleteAlbum(const std::string& name, int userId)
{
    std::string sql =
        "DELETE FROM ALBUMS WHERE NAME='" + name +
        "' AND USER_ID=" + std::to_string(userId) + ";";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);
}

bool DatabaseAccess::doesAlbumExists(const std::string& name, int userId)
{
    table t;

    std::string sql =
        "SELECT * FROM ALBUMS WHERE NAME='" + name +
        "' AND USER_ID=" + std::to_string(userId) + ";";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    return !t.empty();
}

Album DatabaseAccess::openAlbum(const std::string& albumName)
{
    table t;

    std::string sql =
        "SELECT * FROM ALBUMS WHERE NAME = '" + albumName + "';";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    if (t.empty())
        throw std::runtime_error("Album not found");

	//create album object
    int albumId = std::stoi(t[0][0]);
    int userId = std::stoi(t[0][3]);
    std::string name = t[0][1];
    std::string creationDate = t[0][2];

    Album album(userId, name, creationDate);

	//load pictures of album
    table pics;

    std::string sqlPics =
        "SELECT * FROM PICTURES WHERE ALBUM_ID = " + std::to_string(albumId) + ";";

    sqlite3_exec(m_db, sqlPics.c_str(), callback, &pics, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

	for (auto& row : pics)//create a picture for each row in the result, load its tags, and add it to the album
    {
        int picId = std::stoi(row[0]);
        Picture pic(picId, row[1]);

        pic.setPath(row[2]);
        pic.setCreationDate(row[3]);

		table tags;//load tags for picture

        std::string sqlTags =
            "SELECT USER_ID FROM TAGS WHERE PICTURE_ID = " + std::to_string(picId) + ";";

        sqlite3_exec(m_db, sqlTags.c_str(), callback, &tags, &errMsg);
        if (res != SQLITE_OK)
            throw std::runtime_error(errMsg);

		for (auto& tagRow : tags)//tag each user in the picture
        {
            int taggedUserId = std::stoi(tagRow[0]);
            pic.tagUser(taggedUserId);
        }

        album.addPicture(pic);
    }

    return album;
}

void DatabaseAccess::closeAlbum(Album& pAlbum)
{
}

void DatabaseAccess::printAlbums()
{
    table t;

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, "SELECT * FROM ALBUMS;", callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    if (t.empty())
        throw std::runtime_error("No albums found");

	for (auto& row : t)//print each album
    {
        std::cout << "Album: " << row[1]
            << " | Owner: " << row[3]
            << " | Created: " << row[2]
            << std::endl;
    }
}

//picture related
void DatabaseAccess::addPictureToAlbumByName(const std::string& albumName, const Picture& pictureName)
{
    table t;

    std::string sql =
        "SELECT ID FROM ALBUMS WHERE NAME='" + albumName + "';";

    char* errMsg = nullptr;

	int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);//get album id by name
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    if (t.empty())
        throw std::runtime_error("Album not found");

    int albumId = std::stoi(t[0][0]);

    std::string insert =
        "INSERT INTO PICTURES VALUES (" +
        std::to_string(pictureName.getId()) + ",'" +
        pictureName.getName() + "','" +
        pictureName.getPath() + "','" +
        pictureName.getCreationDate() + "'," +
        std::to_string(albumId) + ");";

	res = sqlite3_exec(m_db, insert.c_str(), nullptr, nullptr, &errMsg);//insert picture to album
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);
}

void DatabaseAccess::removePictureFromAlbumByName(const std::string& albumName, const std::string& pictureName)
{
    std::string sql =
        "DELETE FROM PICTURES WHERE NAME = '" + pictureName +
        "' AND ALBUM_ID=(SELECT ID FROM ALBUMS WHERE NAME='" + albumName + "');";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);
}

//tags related
void DatabaseAccess::tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
    std::string sql =
        "INSERT INTO TAGS (PICTURE_ID,USER_ID) "
        "SELECT P.ID," + std::to_string(userId) +
        " FROM PICTURES P JOIN ALBUMS A ON P.ALBUM_ID=A.ID "
        "WHERE P.NAME='" + pictureName +
        "' AND A.NAME='" + albumName + "';";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);
}

void DatabaseAccess::untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
    std::string sql =
        "DELETE FROM TAGS WHERE USER_ID = " + std::to_string(userId) +
        " AND PICTURE_ID=(SELECT P.ID FROM PICTURES P "
        "JOIN ALBUMS A ON P.ALBUM_ID=A.ID "
        "WHERE P.NAME='" + pictureName +
        "' AND A.NAME='" + albumName + "');";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);
}

Picture DatabaseAccess::getPictureByName(const std::string& albumName, const std::string& pictureName)//for open picture command
{
    table t;

    std::string sql =
        "SELECT P.ID, P.NAME, P.LOCATION, P.CREATION_DATE "
        "FROM PICTURES P "
        "JOIN ALBUMS A ON P.ALBUM_ID = A.ID "
        "WHERE P.NAME = '" + pictureName + "' "
        "AND A.NAME = '" + albumName + "';";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    if (t.empty())
        throw std::runtime_error("Picture not found");

    //create picture object
    Picture pic(std::stoi(t[0][0]), t[0][1]);
    pic.setPath(t[0][2]);
    pic.setCreationDate(t[0][3]);

    return pic;
}

//statistics
int DatabaseAccess::countAlbumsOwnedOfUser(const User& user)
{
    table t;

    std::string sql =
        "SELECT COUNT(*) FROM ALBUMS WHERE USER_ID = " +
        std::to_string(user.getId()) + ";";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    return t.empty() ? 0 : std::stoi(t[0][0]);
}

int DatabaseAccess::countAlbumsTaggedOfUser(const User& user)
{
    table t;

    std::string sql =
        "SELECT COUNT(DISTINCT A.ID) "
        "FROM ALBUMS A "
        "JOIN PICTURES P ON A.ID = P.ALBUM_ID "
        "JOIN TAGS T ON P.ID = T.PICTURE_ID "
        "WHERE T.USER_ID = " + std::to_string(user.getId()) + ";";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    return t.empty() ? 0 : std::stoi(t[0][0]);
}

int DatabaseAccess::countTagsOfUser(const User& user)
{
    table t;

    std::string sql =
        "SELECT COUNT(*) FROM TAGS WHERE USER_ID=" +
        std::to_string(user.getId()) + ";";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    return t.empty() ? 0 : std::stoi(t[0][0]);
}

float DatabaseAccess::averageTagsPerAlbumOfUser(const User& user)
{
    int albums = countAlbumsOwnedOfUser(user);
    if (albums == 0)
        return 0;

    return (float)countTagsOfUser(user) / albums;
}

//queries
User DatabaseAccess::getTopTaggedUser()
{
    table t;

    std::string sql =
        "SELECT USER_ID, COUNT(*) as C FROM TAGS "
        "GROUP BY USER_ID ORDER BY C DESC LIMIT 1;";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    if (t.empty())
        throw std::runtime_error("No tags");

    return getUser(std::stoi(t[0][0]));
}

Picture DatabaseAccess::getTopTaggedPicture()
{
    table t;

    std::string sql =
        "SELECT P.ID, P.NAME, P.LOCATION, P.CREATION_DATE "
        "FROM PICTURES P "
        "JOIN TAGS T ON P.ID = T.PICTURE_ID "
        "GROUP BY P.ID "
        "ORDER BY COUNT(T.ID) DESC "
        "LIMIT 1;";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    if (t.empty())
        throw std::runtime_error("No tagged pictures");

	//create picture object
    Picture pic(std::stoi(t[0][0]), t[0][1]);
    pic.setPath(t[0][2]);
    pic.setCreationDate(t[0][3]);

    return pic;
}

std::list<Picture> DatabaseAccess::getTaggedPicturesOfUser(const User& user)
{
    std::list<Picture> pictures;
    table t;

    std::string sql =
        "SELECT P.ID, P.NAME, P.LOCATION, P.CREATION_DATE "
        "FROM PICTURES P "
        "JOIN TAGS T ON P.ID = T.PICTURE_ID "
        "WHERE T.USER_ID = " + std::to_string(user.getId()) + ";";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);
    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

	for (auto& row : t)//create a picture for each row in the result, and push it to the pictures list
    {
        Picture pic(std::stoi(row[0]), row[1]);
        pic.setPath(row[2]);
        pic.setCreationDate(row[3]);

        pictures.push_back(pic);
    }

    return pictures;
}
